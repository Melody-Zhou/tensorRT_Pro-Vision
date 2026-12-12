
#include "h2detr.hpp"
#include <common/cuda_tools.hpp>

namespace H2DETR{

    const int NUM_BOX_ELEMENT = 6;  // left, top, right, bottom, confidence, class

    static __global__ void decode_kernel(float *predict, int num_bboxes, float confidence_threshold,
        float scale_x, float scale_y, int image_width, int image_height, float* parray, int MAX_IMAGE_BOXES){

        int position = blockDim.x * blockIdx.x + threadIdx.x;
        if(position >= num_bboxes)  return;

        // H2-DETR 输出格式: [x1, y1, x2, y2, confidence, class]
        float* pitem     = predict + NUM_BOX_ELEMENT * position;
        float confidence = *(pitem + 4);
        if(confidence < confidence_threshold)
            return;

        float left   = min(max(*(pitem + 0) * scale_x, 0.0f), (float)image_width);
        float top    = min(max(*(pitem + 1) * scale_y, 0.0f), (float)image_height);
        float right  = min(max(*(pitem + 2) * scale_x, 0.0f), (float)image_width);
        float bottom = min(max(*(pitem + 3) * scale_y, 0.0f), (float)image_height);
        if(right <= left || bottom <= top)
            return;

        int index = atomicAdd(parray, 1);
        if(index >= MAX_IMAGE_BOXES)
            return;

        float label = *(pitem + 5);

        float* pout_item = parray + 1 + index * NUM_BOX_ELEMENT;
        *pout_item++ = left;
        *pout_item++ = top;
        *pout_item++ = right;
        *pout_item++ = bottom;
        *pout_item++ = confidence;
        *pout_item++ = int(label + 0.5f);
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
