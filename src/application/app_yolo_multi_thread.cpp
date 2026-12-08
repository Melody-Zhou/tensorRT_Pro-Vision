#include <atomic>
#include <numeric>
#include <thread>
#include <vector>

#include <builder/trt_builder.hpp>
#include <infer/trt_infer.hpp>
#include <common/ilogger.hpp>
#include "app_yolo/yolo.hpp"

using namespace std;

// 线程安全边界：
// - Yolo::Infer 等应用层 Infer 内部有独立 worker + 任务队列，可被多个线程
//   commit()/commits()；每个 job 使用独占的预处理 tensor，引擎只由 worker 访问。
// - 底层 TRT::Infer（load_infer 的返回值）持有单个 execution context/stream，
//   forward() 会修改输入 shape、输出 tensor 和绑定地址，不是线程安全的；
//   必须在每线程各建一个实例，或自行用 mutex 串行化 forward 与 I/O 访问。
// - 销毁前先 join 所有提交线程，不要在 commit 进行中 reset/destroy。

namespace{
    const int kPoolSize    = 2;    // 实例池大小
    const int kThreadCount = 2;    // 单实例多线程提交的线程数
    const int kRounds      = 20;   // 每种模式的重复轮数
}

static vector<cv::Mat> load_images(){
    auto files = iLogger::find_files("inference", "*.jpg;*.jpeg;*.png;*.gif;*.tif");
    vector<cv::Mat> images;
    for(auto& file : files){
        auto image = cv::imread(file);
        if(!image.empty())
            images.emplace_back(image);
    }
    return images;
}

static void ensure_engine(const string& model){
    string mode_name = TRT::mode_string(TRT::Mode::FP32);
    string onnx_file = iLogger::format("%s.onnx", model.c_str());
    string engine_file = iLogger::format("%s.%s.trtmodel", model.c_str(), mode_name.c_str());
    if(iLogger::exists(engine_file))
        return;

    INFO("Compiling engine %s ...", engine_file.c_str());
    auto int8process = [](int current, int count, const vector<string>& files, shared_ptr<TRT::Tensor>& tensor){
        for(int i = 0; i < files.size(); ++i){
            auto image = cv::imread(files[i]);
            Yolo::image_to_tensor(image, tensor, Yolo::Type::YOLO26, i);
        }
    };
    TRT::compile(TRT::Mode::FP32, 16, onnx_file, engine_file, int8process, "inference");
}

static shared_ptr<Yolo::Infer> create_engine(const string& engine_file){
    return Yolo::create_infer(
        engine_file, Yolo::Type::YOLO26, 0,
        0.25f, 0.45f, Yolo::NMSMethod::FastGPU, 1024, false
    );
}

static void warmup(const shared_ptr<Yolo::Infer>& engine, const vector<cv::Mat>& images){
    for(int i = 0; i < 3; ++i){
        auto futures = engine->commits(images);
        futures.back().get();
    }
}

// 方式一：单实例 + 批处理（推荐默认起点）
// 所有图片一次性提交，worker 内部按 batch 推理；预处理与推理通过
// MonopolyAllocator 的预取缓冲重叠。实现最简单、显存最省；实际吞吐
// 收益受模型与引擎 profile（opt batch）影响，以本示例打印的实测值为准。
static void benchmark_batch(const string& engine_file, const vector<cv::Mat>& images){
    auto engine = create_engine(engine_file);
    if(engine == nullptr){
        INFOE("create engine failed");
        return;
    }
    warmup(engine, images);

    size_t total = 0;
    double begin = iLogger::timestamp_now_float();
    for(int r = 0; r < kRounds; ++r){
        auto futures = engine->commits(images);
        futures.back().get();
        total += images.size();
    }
    double cost = iLogger::timestamp_now_float() - begin;
    INFO("[batch ] 1 instance, batch=%zu | %.2f ms/img | %.2f img/s",
        images.size(), cost / total, total * 1000.0 / cost);
}

// 方式二：单实例 + 多线程提交
// commit() 通过任务队列 + 锁保证线程安全，worker 会把并发提交的请求攒批；
// 但 preprocess() 在调用线程执行，线程数增多会拉高单请求延迟。
static void benchmark_shared(const string& engine_file, const vector<cv::Mat>& images){
    auto engine = create_engine(engine_file);
    if(engine == nullptr){
        INFOE("create engine failed");
        return;
    }
    warmup(engine, images);

    atomic<bool> go{false};
    vector<double> latencies(kThreadCount, 0);
    vector<thread> threads;
    double begin = iLogger::timestamp_now_float();
    for(int t = 0; t < kThreadCount; ++t){
        threads.emplace_back([&, t](){
            while(!go.load()){}
            double sum = 0;
            for(int r = 0; r < kRounds; ++r){
                for(auto& image : images){
                    double t0 = iLogger::timestamp_now_float();
                    engine->commit(image).get();
                    sum += iLogger::timestamp_now_float() - t0;
                }
            }
            latencies[t] = sum / (kRounds * images.size());
        });
    }
    go = true;
    for(auto& th : threads)
        th.join();

    double cost = iLogger::timestamp_now_float() - begin;
    size_t total = (size_t)kThreadCount * kRounds * images.size();
    double avg_latency = accumulate(latencies.begin(), latencies.end(), 0.0) / latencies.size();
    INFO("[shared] 1 instance, %d threads | avg latency %.2f ms | %.2f img/s",
        kThreadCount, avg_latency, total * 1000.0 / cost);
}

// 方式三：实例池
// 每线程一个独立 Infer（engine/context/stream/缓冲各自独立），实例串行创建。
// 适合多路流或需要延迟隔离的场景；显存与 engine 开销随实例数线性增长。
static void benchmark_pool(const string& engine_file, const vector<cv::Mat>& images){
    vector<shared_ptr<Yolo::Infer>> engines;
    for(int i = 0; i < kPoolSize; ++i){
        auto engine = create_engine(engine_file);
        if(engine == nullptr){
            INFOE("create engine failed");
            return;
        }
        engines.emplace_back(engine);
    }
    for(auto& engine : engines)
        warmup(engine, images);

    atomic<bool> go{false};
    vector<double> latencies(kPoolSize, 0);
    vector<thread> threads;
    double begin = iLogger::timestamp_now_float();
    for(int t = 0; t < kPoolSize; ++t){
        threads.emplace_back([&, t](){
            while(!go.load()){}
            double sum = 0;
            for(int r = 0; r < kRounds; ++r){
                for(auto& image : images){
                    double t0 = iLogger::timestamp_now_float();
                    engines[t]->commit(image).get();
                    sum += iLogger::timestamp_now_float() - t0;
                }
            }
            latencies[t] = sum / (kRounds * images.size());
        });
    }
    go = true;
    for(auto& th : threads)
        th.join();

    double cost = iLogger::timestamp_now_float() - begin;
    size_t total = (size_t)kPoolSize * kRounds * images.size();
    double avg_latency = accumulate(latencies.begin(), latencies.end(), 0.0) / latencies.size();
    INFO("[pool  ] %d instances | avg latency %.2f ms | %.2f img/s",
        kPoolSize, avg_latency, total * 1000.0 / cost);
}

int app_yolo_multi_thread(){

    const string model = "yolo26s";
    ensure_engine(model);

    string engine_file = iLogger::format("%s.FP32.trtmodel", model.c_str());
    auto images = load_images();
    if(images.empty()){
        INFOE("No images found in inference/");
        return -1;
    }

    INFO("Images: %zu, rounds: %d", images.size(), kRounds);
    benchmark_batch(engine_file, images);
    benchmark_shared(engine_file, images);
    benchmark_pool(engine_file, images);

    INFO("recommend: 从单实例批处理开始；用本示例对比后，如实例池吞吐更高且显存允许，可用 2-4 个实例；不要每图一线程各建引擎");
    return 0;
}
