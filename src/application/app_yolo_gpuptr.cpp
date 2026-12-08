
#include <builder/trt_builder.hpp>
#include <infer/trt_infer.hpp>
#include <common/ilogger.hpp>
#include <common/cuda_tools.hpp>
#include "app_yolo_gpuptr/yolo_gpuptr.hpp"

using namespace std;

static const char* cocolabels[] = {
    "person", "bicycle", "car", "motorcycle", "airplane",
    "bus", "train", "truck", "boat", "traffic light", "fire hydrant",
    "stop sign", "parking meter", "bench", "bird", "cat", "dog", "horse",
    "sheep", "cow", "elephant", "bear", "zebra", "giraffe", "backpack",
    "umbrella", "handbag", "tie", "suitcase", "frisbee", "skis",
    "snowboard", "sports ball", "kite", "baseball bat", "baseball glove",
    "skateboard", "surfboard", "tennis racket", "bottle", "wine glass",
    "cup", "fork", "knife", "spoon", "bowl", "banana", "apple", "sandwich",
    "orange", "broccoli", "carrot", "hot dog", "pizza", "donut", "cake",
    "chair", "couch", "potted plant", "bed", "dining table", "toilet", "tv",
    "laptop", "mouse", "remote", "keyboard", "cell phone", "microwave",
    "oven", "toaster", "sink", "refrigerator", "book", "clock", "vase",
    "scissors", "teddy bear", "hair drier", "toothbrush"
};

static void append_to_file(const string& file, const string& data){
    FILE* f = fopen(file.c_str(), "a+");
    if(f == nullptr){
        INFOE("Open %s failed.", file.c_str());
        return;
    }

    fprintf(f, "%s\n", data.c_str());
    fclose(f);
}

// BT.601 limited range, 与 convert_nv12_to_bgr_kernel 的转换公式对应
static void bgr_to_nv12(const cv::Mat& bgr, vector<uint8_t>& nv12, int linesize){

    int width  = bgr.cols;
    int height = bgr.rows;
    nv12.assign((size_t)linesize * height * 3 / 2, 0);

    uint8_t* y_plane  = nv12.data();
    uint8_t* uv_plane = y_plane + (size_t)linesize * height;

    for(int r = 0; r < height; ++r){
        const uint8_t* row = bgr.ptr<uint8_t>(r);
        for(int c = 0; c < width; ++c){
            float B = row[c * 3 + 0];
            float G = row[c * 3 + 1];
            float R = row[c * 3 + 2];
            y_plane[(size_t)r * linesize + c] = cv::saturate_cast<uint8_t>(0.257f * R + 0.504f * G + 0.098f * B + 16.0f);
        }
    }

    for(int r = 0; r < height; r += 2){
        for(int c = 0; c < width; c += 2){
            float B = 0, G = 0, R = 0;
            for(int dy = 0; dy < 2; ++dy){
                const uint8_t* row = bgr.ptr<uint8_t>(r + dy);
                for(int dx = 0; dx < 2; ++dx){
                    B += row[(c + dx) * 3 + 0];
                    G += row[(c + dx) * 3 + 1];
                    R += row[(c + dx) * 3 + 2];
                }
            }
            B *= 0.25f;  G *= 0.25f;  R *= 0.25f;

            uint8_t* p = uv_plane + (size_t)(r / 2) * linesize + c;
            p[0] = cv::saturate_cast<uint8_t>(-0.148f * R - 0.291f * G + 0.439f * B + 128.0f);
            p[1] = cv::saturate_cast<uint8_t>( 0.439f * R - 0.368f * G - 0.071f * B + 128.0f);
        }
    }
}

static void inference_and_performance(int deviceid, const string& engine_file, TRT::Mode mode, YoloGPUPtr::Type type, const string& model_name){

    auto engine = YoloGPUPtr::create_infer(
        engine_file,                    // engine file
        type,                           // yolo type
        deviceid,                       // gpu id
        0.25f,                          // confidence threshold
        0.45f,                          // nms threshold
        YoloGPUPtr::NMSMethod::FastGPU, // NMS method, fast GPU / CPU
        1024                            // max objects
    );
    if(engine == nullptr){
        INFOE("Engine is nullptr");
        return;
    }

    auto files = iLogger::find_files("inference", "*.jpg;*.jpeg;*.png;*.gif;*.tif");
    vector<cv::Mat> images;
    vector<YoloGPUPtr::Image> images_gpu;
    vector<uint8_t*> device_images;
    auto stream = (cudaStream_t)engine->stream();

    // 演示用：一次性把 CPU 图像上传到 GPU，上传不计入下方推理耗时。
    // 实际逐帧管线不要照搬这种 pageable + 每图同步的写法：
    // 优先直接传 GPUBGR/GPUYUVNV12 设备指针；必须上传时使用 pinned staging
    //（cudaMallocHost）+ 异步拷贝，并与推理重叠。
    for(int i = 0; i < files.size(); ++i){
        auto image           = cv::imread(files[i]);
        size_t image_size    = image.rows * image.cols * 3;
        uint8_t* pimage_data = nullptr;

        checkCudaRuntime(cudaMalloc(&pimage_data, image_size));
        checkCudaRuntime(cudaMemcpyAsync(pimage_data, image.data, image_size, cudaMemcpyHostToDevice, stream));
        checkCudaRuntime(cudaStreamSynchronize(stream));

        images.emplace_back(image);
        images_gpu.emplace_back(pimage_data, image.cols, image.rows, deviceid, stream, YoloGPUPtr::ImageType::GPUBGR);
        device_images.emplace_back(pimage_data);
    }

    // warmup
    vector<shared_future<YoloGPUPtr::BoxArray>> boxes_array;
    for(int i = 0; i < 10; ++i)
        boxes_array = engine->commits(images_gpu);
    boxes_array.back().get();
    boxes_array.clear();

    /////////////////////////////////////////////////////////
    const int ntest = 100;
    auto begin_timer = iLogger::timestamp_now_float();

    for(int i  = 0; i < ntest; ++i)
        boxes_array = engine->commits(images_gpu);

    // wait all result
    boxes_array.back().get();

    float inference_average_time = (iLogger::timestamp_now_float() - begin_timer) / ntest / images.size();
    auto type_name = Yolo::type_name(type);
    auto mode_name = TRT::mode_string(mode);
    INFO("%s[%s] average: %.2f ms / image, FPS: %.2f", engine_file.c_str(), type_name, inference_average_time, 1000 / inference_average_time);
    append_to_file("perf.result.log", iLogger::format("%s,%s,%s,%f", model_name.c_str(), type_name, mode_name, inference_average_time));

    string root = iLogger::format("%s_%s_%s_result", model_name.c_str(), type_name, mode_name);
    iLogger::rmtree(root);
    iLogger::mkdir(root);

    for(int i = 0; i < boxes_array.size(); ++i){

        auto& image = images[i];
        auto boxes  = boxes_array[i].get();

        for(auto& obj : boxes){
            uint8_t b, g, r;
            tie(b, g, r) = iLogger::random_color(obj.class_label);
            cv::rectangle(image, cv::Point(obj.left, obj.top), cv::Point(obj.right, obj.bottom), cv::Scalar(b, g, r), 5);

            auto name    = cocolabels[obj.class_label];
            auto caption = iLogger::format("%s %.2f", name, obj.confidence);
            int width    = cv::getTextSize(caption, 0, 1, 2, nullptr).width + 10;
            cv::rectangle(image, cv::Point(obj.left-3, obj.top-33), cv::Point(obj.left + width, obj.top), cv::Scalar(b, g, r), -1);
            cv::putText(image, caption, cv::Point(obj.left, obj.top-5), 0, 1, cv::Scalar::all(0), 2, 16);
        }

        string file_name = iLogger::file_name(files[i], false);
        string save_path = iLogger::format("%s/%s.jpg", root.c_str(), file_name.c_str());
        INFO("Save to %s, %d object, average time %.2f ms", save_path.c_str(), boxes.size(), inference_average_time);
        cv::imwrite(save_path, image);
    }

    for(auto pimage : device_images)
        checkCudaRuntime(cudaFree(pimage));
    engine.reset();
}

// 对比 CPU / GPUBGR / NV12 三种输入的结果，并验证带行对齐的 linesize
static void test_single_image(){

    auto engine = YoloGPUPtr::create_infer(
        "yolo26s.FP32.trtmodel",        // engine file
        YoloGPUPtr::Type::YOLO26,       // yolo type
        0,                              // gpu id
        0.25f,                          // confidence threshold
        0.45f,                          // nms threshold
        YoloGPUPtr::NMSMethod::FastGPU, // NMS method, fast GPU / CPU
        1024                            // max objects
    );
    if(engine == nullptr){
        INFOE("Engine is nullptr");
        return;
    }

    cv::Mat image = cv::imread("inference/car.jpg");
    if(image.empty()){
        INFOE("Image is empty");
        return;
    }

    auto stream = (cudaStream_t)engine->stream();
    auto boxes_cpu = engine->commit(image).get();

    size_t image_size = image.rows * image.cols * 3;
    uint8_t* pimage_bgr = nullptr;
    checkCudaRuntime(cudaMalloc(&pimage_bgr, image_size));
    checkCudaRuntime(cudaMemcpyAsync(pimage_bgr, image.data, image_size, cudaMemcpyHostToDevice, stream));
    checkCudaRuntime(cudaStreamSynchronize(stream));

    auto boxes_gpu = engine->commit(
        YoloGPUPtr::Image(pimage_bgr, image.cols, image.rows, 0, stream, YoloGPUPtr::ImageType::GPUBGR)
    ).get();

    int nv12_count = -1;
    if(image.cols % 2 == 0 && image.rows % 2 == 0){
        vector<uint8_t> nv12;
        int linesize = iLogger::upbound((int)image.cols, 256);
        bgr_to_nv12(image, nv12, linesize);

        uint8_t* pimage_nv12 = nullptr;
        checkCudaRuntime(cudaMalloc(&pimage_nv12, nv12.size()));
        checkCudaRuntime(cudaMemcpyAsync(pimage_nv12, nv12.data(), nv12.size(), cudaMemcpyHostToDevice, stream));
        checkCudaRuntime(cudaStreamSynchronize(stream));

        auto boxes_nv12 = engine->commit(
            YoloGPUPtr::Image(pimage_nv12, image.cols, image.rows, linesize, 0, stream, YoloGPUPtr::ImageType::GPUYUVNV12)
        ).get();
        nv12_count = boxes_nv12.size();
        checkCudaRuntime(cudaFree(pimage_nv12));
    }

    auto sort_boxes = [](YoloGPUPtr::BoxArray boxes){
        std::sort(boxes.begin(), boxes.end(), [](const YoloGPUPtr::Box& a, const YoloGPUPtr::Box& b){
            return a.confidence > b.confidence;
        });
        return boxes;
    };

    auto sorted_cpu = sort_boxes(boxes_cpu);
    auto sorted_gpu = sort_boxes(boxes_gpu);
    float max_score_diff = 0;
    float max_box_diff   = 0;
    for(size_t i = 0; i < min(sorted_cpu.size(), sorted_gpu.size()); ++i){
        auto& a = sorted_cpu[i];
        auto& b = sorted_gpu[i];
        max_score_diff = max(max_score_diff, fabs(a.confidence - b.confidence));
        max_box_diff   = max(max_box_diff, fabs(a.left - b.left));
        max_box_diff   = max(max_box_diff, fabs(a.top - b.top));
        max_box_diff   = max(max_box_diff, fabs(a.right - b.right));
        max_box_diff   = max(max_box_diff, fabs(a.bottom - b.bottom));
    }

    INFO("check: CPU %zu boxes, GPUBGR %zu boxes, NV12 %d boxes, max score diff %.6f, max box diff %.4f",
        boxes_cpu.size(), boxes_gpu.size(), nv12_count, max_score_diff, max_box_diff);

    checkCudaRuntime(cudaFree(pimage_bgr));
    engine.reset();
}

static void test(YoloGPUPtr::Type type, TRT::Mode mode, const string& model){

    int deviceid = 0;
    auto mode_name = TRT::mode_string(mode);
    TRT::set_device(deviceid);

    auto int8process = [=](int current, int count, const vector<string>& files, shared_ptr<TRT::Tensor>& tensor){

        INFO("Int8 %d / %d", current, count);

        for(int i = 0; i < files.size(); ++i){
            auto image = cv::imread(files[i]);
            YoloGPUPtr::image_to_tensor(image, tensor, type, i);
        }
    };

    const char* name = model.c_str();
    INFO("===================== test %s %s %s ==================================", Yolo::type_name(type), mode_name, name);

    string onnx_file = iLogger::format("%s.onnx", name);
    string model_file = iLogger::format("%s.%s.trtmodel", name, mode_name);
    int test_batch_size = 16;

    if(not iLogger::exists(model_file)){
        TRT::compile(
            mode,                       // FP32、FP16、INT8
            test_batch_size,            // max batch size
            onnx_file,                  // source
            model_file,                 // save to
            int8process,
            "inference"
        );
    }

    inference_and_performance(deviceid, model_file, mode, type, name);
}

int app_yolo_gpuptr(){

    /*
    注意：
    1. 默认使用 FP32 构建引擎，与 README 中 trtexec 默认命令一致；
    2. FP16 可选，若精度异常请改用 FP32。
    */

    test(YoloGPUPtr::Type::YOLO26, TRT::Mode::FP32, "yolo26s");
    test_single_image();
    return 0;
}
