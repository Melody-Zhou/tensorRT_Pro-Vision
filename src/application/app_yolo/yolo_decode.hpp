#ifndef YOLO_DECODE_HPP
#define YOLO_DECODE_HPP

#include "yolo.hpp"
#include <cuda_runtime_api.h>

namespace Yolo{

    // defined in yolo_decode.cu
    void decode_kernel_invoker(
        float* predict, int num_bboxes, int num_classes, float confidence_threshold,
        float* invert_affine_matrix, float* parray,
        int max_objects, cudaStream_t stream, Type type
    );

    void nms_kernel_invoker(
        float* parray, float nms_threshold, int max_objects, cudaStream_t stream
    );

}; // namespace Yolo

#endif // YOLO_DECODE_HPP
