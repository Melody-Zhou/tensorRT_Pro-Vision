#ifndef YOLO_GPUPTR_HPP
#define YOLO_GPUPTR_HPP

#include <vector>
#include <memory>
#include <string>
#include <future>
#include <opencv2/opencv.hpp>
#include <common/trt_tensor.hpp>
#include <common/object_detector.hpp>
#include "app_yolo/yolo.hpp"

/**
 * @brief 允许直接提供GPU图像地址（BGR / NV12）进行推理
 */
namespace YoloGPUPtr{

    using namespace std;
    using namespace ObjectDetector;

    using Type      = Yolo::Type;
    using NMSMethod = Yolo::NMSMethod;

    enum class ImageType : int{
        CVMat      = 0,
        GPUYUVNV12 = 1,  // nv12
        GPUBGR     = 2,  // BGR
    };

    struct Image{
        ImageType type = ImageType::CVMat;
        cv::Mat cvmat;

        // GPU image
        TRT::CUStream stream = nullptr;
        uint8_t* device_data = nullptr;
        int width = 0, height = 0;
        int linesize = 0;       // 每行字节数，0表示按紧密排列推断
        int device_id = 0;

        Image() = default;
        Image(const cv::Mat& cvmat):cvmat(cvmat), type(ImageType::CVMat){}
        Image(uint8_t* device_data, int width, int height, int linesize, int device_id, TRT::CUStream stream, ImageType type)
        :type(type), stream(stream), device_data(device_data), width(width), height(height), linesize(linesize), device_id(device_id){}
        Image(uint8_t* device_data, int width, int height, int device_id, TRT::CUStream stream, ImageType type)
        :Image(device_data, width, height, 0, device_id, stream, type){}

        int get_width() const{return type == ImageType::CVMat ? cvmat.cols : width;}
        int get_height() const{return type == ImageType::CVMat ? cvmat.rows : height;}
        int get_linesize() const{
            if(linesize > 0) return linesize;
            return type == ImageType::GPUYUVNV12 ? get_width() : get_width() * 3;
        }
        cv::Size get_size() const{return cv::Size(get_width(), get_height());}
        bool empty() const{return type == ImageType::CVMat ? cvmat.empty() : (device_data == nullptr || width < 1 || height < 1);}
        size_t get_data_size() const{
            switch(type){
                case ImageType::CVMat: return cvmat.total() * cvmat.elemSize();
                case ImageType::GPUYUVNV12: return (size_t)get_linesize() * get_height() * 3 / 2;
                case ImageType::GPUBGR: return (size_t)get_linesize() * get_height();
                default: return 0;
            }
        }
    };

    void image_to_tensor(const cv::Mat& image, shared_ptr<TRT::Tensor>& tensor, Type type, int ibatch);

    class Infer{
    public:
        virtual shared_future<BoxArray> commit(const Image& image) = 0;
        virtual vector<shared_future<BoxArray>> commits(const vector<Image>& images) = 0;
        virtual void* stream() = 0;  // cudaStream_t
    };

    shared_ptr<Infer> create_infer(
        const string& engine_file, Type type, int gpuid,
        float confidence_threshold=0.25f, float nms_threshold=0.5f,
        NMSMethod nms_method = NMSMethod::FastGPU, int max_objects = 1024
    );

}; // namespace YoloGPUPtr

#endif // YOLO_GPUPTR_HPP
