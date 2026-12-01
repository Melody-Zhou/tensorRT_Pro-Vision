
#include "dfine.hpp"
#include <common/cuda_tools.hpp>

namespace DFINE{

    const int NUM_BOX_ELEMENT = 6;  // left, top, right, bottom, confidence, class

    static __global__ void decode_kernel(float *predict, int num_bboxes, float confidence_threshold,
        float scale_x, float scale_y, int image_width, int image_height, float* parray, int MAX_IMAGE_BOXES){

        int position = blockDim.x * blockIdx.x + threadIdx.x;
        if(position >= num_bboxes)  return;

        // D-FINE 输出格式: [x1, y1, x2, y2, confidence, class]
        float* pitem     = predict + NUM_BOX_ELEMENT * position;
        float confidence = *(pitem + 4);
        float label      = *(pitem + 5);
        if(confidence < confidence_threshold)
            return;

        int index = atomicAdd(parray, 1);
        if(index >= MAX_IMAGE_BOXES)
            return;

        float left       = *pitem++;
        float top        = *pitem++;
        float right      = *pitem++;
        float bottom     = *pitem++;
        // 映射回原图并裁剪到图像边界
        left   = min(max(left   * scale_x, 0.0f), (float)image_width);
        top    = min(max(top    * scale_y, 0.0f), (float)image_height);
        right  = min(max(right  * scale_x, 0.0f), (float)image_width);
        bottom = min(max(bottom * scale_y, 0.0f), (float)image_height);

        float* pout_item = parray + 1 + index * NUM_BOX_ELEMENT;
        *pout_item++ = left;
        *pout_item++ = top;
        *pout_item++ = right;
        *pout_item++ = bottom;
        *pout_item++ = confidence;
        *pout_item++ = label;
    }

    void decode_kernel_invoker(float *predict, int num_bboxes, float confidence_threshold,
        float scale_x, float scale_y, int image_width, int image_height,
        float* parray, int max_objects, cudaStream_t stream){

        auto grid  = CUDATools::grid_dims(num_bboxes);
        auto block = CUDATools::block_dims(num_bboxes);
        checkCudaKernel(decode_kernel<<<grid, block, 0, stream>>>(
            predict, num_bboxes, confidence_threshold,
            scale_x, scale_y, image_width, image_height, parray, max_objects));
    }
};
