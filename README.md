
<div align="center">

<h1>tensorRT_Pro-Vision</h1>

<p><strong>高性能 · 多任务 · 端到端 GPU 的 TensorRT C++ 视觉推理框架</strong></p>

<p>
  <a href="#quick-start">Quick Start</a> ·
  <a href="#environment">Environment</a> ·
  <a href="#whats-new">What's New</a> ·
  <a href="#model-download">Model Downloads</a> ·
  <a href="#supported-tasks">Tasks</a> ·
  <a href="#gallery">Gallery</a> ·
  <a href="#architecture">Architecture</a> ·
  <a href="#api">API</a>
</p>

<p>
  <img alt="TensorRT" src="https://img.shields.io/badge/TensorRT-8.x%20%7C%2010.x-76B900?style=flat-square&logo=nvidia&logoColor=white">
  <img alt="CUDA" src="https://img.shields.io/badge/CUDA-11.x%20%7C%2012.x-76B900?style=flat-square&logo=nvidia&logoColor=white">
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-11-00599C?style=flat-square&logo=cplusplus&logoColor=white">
  <img alt="OpenCV" src="https://img.shields.io/badge/OpenCV-4.x-5C3EE8?style=flat-square&logo=opencv&logoColor=white">
  <img alt="Linux" src="https://img.shields.io/badge/Platform-Linux-FCC624?style=flat-square&logo=linux&logoColor=black">
  <img alt="License" src="https://img.shields.io/badge/License-MIT-yellow?style=flat-square">
</p>

<p>
  <img alt="Tasks" src="https://img.shields.io/badge/Tasks-20%2B-1f6feb?style=flat-square">
  <a href="https://github.com/Melody-Zhou/tensorRT_Pro-Vision/stargazers"><img alt="Stars" src="https://img.shields.io/github/stars/Melody-Zhou/tensorRT_Pro-Vision?style=flat-square"></a>
  <a href="https://github.com/Melody-Zhou/tensorRT_Pro-Vision/network/members"><img alt="Forks" src="https://img.shields.io/github/forks/Melody-Zhou/tensorRT_Pro-Vision?style=flat-square"></a>
  <a href="https://github.com/Melody-Zhou/tensorRT_Pro-Vision/releases"><img alt="Release" src="https://img.shields.io/github/v/tag/Melody-Zhou/tensorRT_Pro-Vision?style=flat-square"></a>
</p>

</div>

> 一套 TensorRT C++ 代码，覆盖 **检测、分类、实例分割、语义分割、姿态、OBB、深度、OCR、车道线与多目标跟踪**；预处理、后处理、NMS 全部 GPU 加速。

从 [shouxieai/tensorRT_Pro](https://github.com/shouxieai/tensorRT_Pro) fork 并重构而来，面向多任务、低延迟的 C++ 部署场景。

<a id="quick-start" name="quick-start"></a>

## Quick Start

```shell
git clone https://github.com/Melody-Zhou/tensorRT_Pro-Vision.git
cd tensorRT_Pro-Vision
# 修改 Makefile 中的 TensorRT / CUDA / cuDNN / OpenCV 路径
make -j$(nproc)
# 按任务文档导出 ONNX 并放入 workspace/，然后：
cd workspace && ./pro <task_name>
```

部分任务会在首次运行时自动从 ONNX 构建 TensorRT engine，其余任务通过 `workspace/*_build.sh` 生成；完整的依赖版本、Makefile/CMake 配置与各任务模型导出步骤见 [环境配置](#environment) 和 [任务文档](#supported-tasks)。

<a id="environment" name="environment"></a>

## Environment

该项目依赖于 CUDA、cuDNN、TensorRT、OpenCV 库，请在 **Makefile** 或 **CMakeLists.txt** 中手动指定路径配置。

| 依赖 | TensorRT 8.x 推荐 | TensorRT 10.x 推荐 |
|---|---|---|
| CUDA | >= 10.2 | >= 12.0 |
| cuDNN | >= 8.x | >= 9.x |
| TensorRT | >= 8.4 | >= 10.0 |
| OpenCV | >= 4.x | >= 4.x |

<details>
<summary>Makefile 编译</summary>

1. 修改 Makefile 中的库文件路径与 `cuda_arch`：

```makefile
# ===== TensorRT 8.x =====
lean_tensor_rt := /opt/TensorRT-8.6.1.6
lean_cudnn     := /home/zhouwenguang/lean/cudnn-8.5.0.96
lean_cuda      := /usr/local/cuda-11.4
lean_opencv    := /home/zhouwenguang/lean/opencv-4.6.0

# ===== 或者 TensorRT 10.x =====
# lean_tensor_rt := /home/zhouwenguang/lean/TensorRT-10.16.1
# lean_cudnn     := /home/zhouwenguang/lean/cudnn-9.18.0
# lean_cuda      := /usr/local/cuda-12.8
# lean_opencv    := /home/zhouwenguang/lean/opencv-4.6.0

# 根据显卡修改，例如 A30：compute_80 / sm_80
cuda_arch := -gencode=arch=compute_80,code=sm_80
```
2. 编译：

```shell
make -j$(nproc)
```

</details>

<details>
<summary>CMakeLists.txt 编译</summary>

1. 修改 CMakeLists.txt 中的库文件路径

2. 编译：

```shell
mkdir build && cd build
cmake .. && make -j$(nproc)
```

</details>

<a id="whats-new" name="whats-new"></a>

## What's New

- **2026/12**：新增 D-FINE、NanoDet、H2-DETR 检测；YOLO GPU 指针输入（`yolo_gpuptr`）；并发/多线程示例（`yolo_multi_thread`）；补充 D-FINE 在 TensorRT 10.x 批量推理下的 gather-bilinear 导出说明。
- **2026/10**：新增 **YOLO26-Depth** 单目米制深度估计，支持动态 batch、`align_corners` 后处理与 Spectral/metric 可视化。
- **2026/6/26**：TensorRT 10.x 全面支持；移除 vendored ONNX parser 与 protobuf 依赖；修复 `getMaxBatchSize()` 警告；仓库更名为 **tensorRT_Pro-Vision**。

<details>
<summary>完整更新记录</summary>

完整历史更新记录（2023–2026）请查看 [v1.0.0 README](https://github.com/Melody-Zhou/tensorRT_Pro-Vision/blob/v1.0.0/README.md)。

</details>

<a id="model-download" name="model-download"></a>

## Model Downloads

ONNX 测试模型包：[Baidu Drive](https://pan.baidu.com/s/1MbPYzUEkONsjCPOudiTt1A?pwd=onnx)（提取码 `onnx`）

下载后放入 `workspace/`，执行 `./pro <task_name>`；如未找到所需模型，请按 [任务文档](#supported-tasks) 自行导出。

## Why this repo

- **20+ 模型，一个可执行文件**：`workspace/pro` 通过任务名切换模型，无需为每个任务维护独立工程。
- **全链路 GPU**：resize、normalize、decode、NMS、depth resize 均为 CUDA kernel，避免 CPU↔GPU 往返。
- **TensorRT 8.x / 10.x 自适应**：通过 `NV_TENSORRT_MAJOR` 条件编译兼容两代 API，不依赖 protobuf。
- **动态 Batch + 三种精度**：FP32 / FP16 / INT8，内置 Entropy 与 MinMax 校准器。
- **模块化扩展**：新增任务只需实现 `preprocess()`、`worker()` 和后处理 kernel。

<a id="supported-tasks" name="supported-tasks"></a>

## Supported Tasks

| 类别 | 已支持模型 |
| :--- | :--- |
| 检测 | YOLOv3 · YOLOv5 · YOLOv6 · YOLOv7 · YOLOv8 · YOLOv9 · YOLOv10 · YOLO11 · YOLOv12 · YOLOv13 · YOLO26 · NanoDet · RT-DETR · RF-DETR · D-FINE · H2-DETR |
| 分类 | YOLOv8-Cls · YOLO11-Cls · YOLO26-Cls |
| 分割 | YOLOv8-Seg · YOLO11-Seg · YOLO26-Seg · YOLO26-Sem |
| 姿态 | YOLOv8-Pose · YOLO11-Pose · YOLO26-Pose · RTMO |
| 旋转框 | YOLOv8-OBB · YOLO11-OBB · YOLO26-OBB |
| 深度 | Depth-Anything V1/V2 · **YOLO26-Depth** |
| OCR | PP-OCRv4（det / cls / rec） |
| 车道线 | LaneATT · CLRNet · CLRerNet |
| 跟踪 | ByteTrack |
| 自定义插件 | LayerNorm · DCNv2 · HSigmoid · HSwish · ScatterND |

**任务文档**：按模型系列分组，点击系列标题展开；每个模型仍可单独折叠。

[YOLO 经典](#docs-yolo-classic) · [YOLOv8](#docs-yolov8) · [YOLOv9–v11](#docs-yolo9-11) · [YOLOv12/v13](#docs-yolo12-13) · [YOLO26](#docs-yolo26) · [GPU 指针输入](#docs-yolo-gpuptr) · [并发与多线程](#docs-concurrency) · [NanoDet](#docs-nanodet) · [DETR](#docs-detr) · [H2-DETR](#docs-h2detr) · [深度估计](#docs-depth) · [OCR](#docs-ocr) · [车道线](#docs-lane) · [姿态与跟踪](#docs-pose-track) · [自定义插件](#docs-plugins)

<a id="docs-yolo-classic" name="docs-yolo-classic"></a>

<details>
<summary><b>YOLO 经典系列</b> · YOLOv3 / YOLOX / YOLOv5 / YOLOv6 / YOLOv7</summary>

<details>
<summary>YOLOv3支持</summary>

1. 下载 YOLOv3

```shell
git clone https://github.com/ultralytics/yolov3.git
```

2. 修改代码, 保证动态 batch

```python
# ========== export.py ==========

# yolov3/export.py第160行
# output_names = ['output0', 'output1'] if isinstance(model, SegmentationModel) else ['output0']
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 1: 'anchors'}  # shape(1,25200,85)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#         elif isinstance(model, DetectionModel):
#             dynamic['output0'] = {0: 'batch', 1: 'anchors'}  # shape(1,25200,85)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(model, SegmentationModel) else ['output']
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 1: 'anchors'}  # shape(1,25200,85)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1,25200,85)
```

3. 导出 onnx 模型

```shell
cd yolov3
python export.py --weights=yolov3.pt --dynamic --simplify --include=onnx --opset=11
```

4. 复制模型并执行

```shell
cp yolov3/yolov3.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision

# 修改代码在 src/application/app_yolo.cpp: app_yolo 函数中, 使用 V3 的方式即可运行
# test(Yolo::Type::V3, TRT::Mode::FP32, "yolov3");

make yolo -j64
```

</details>

<details>
<summary>YOLOX支持</summary>

1. 下载 YOLOX

```shell
git clone https://github.com/Megvii-BaseDetection/YOLOX.git
```

2. 导出 onnx 模型

```shell
cd YOLOX
export PYTHONPATH=$PYTHONPATH:.
python tools/export_onnx.py -c yolox_s.pth -f exps/default/yolox_s.py --output-name=yolox_s.onnx --dynamic --decode_in_inference
```

3. 复制模型并执行

```shell
cp YOLOX/yolox_s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision

# 修改代码在 src/application/app_yolo.cpp: app_yolo 函数中, 使用 X 的方式即可运行
# test(Yolo::Type::X, TRT::Mode::FP32, "yolox_s");

make yolo -j64
```

</details>

<details>
<summary>YOLOv5支持</summary>

1. 下载 YOLOv5

```shell
git clone https://github.com/ultralytics/yolov5.git
```

2. 修改代码, 保证动态 batch

```python
# ========== export.py ==========

# yolov5/export.py第160行
# output_names = ['output0', 'output1'] if isinstance(model, SegmentationModel) else ['output0']
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 1: 'anchors'}  # shape(1,25200,85)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#         elif isinstance(model, DetectionModel):
#             dynamic['output0'] = {0: 'batch', 1: 'anchors'}  # shape(1,25200,85)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(model, SegmentationModel) else ['output']
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 1: 'anchors'}  # shape(1,25200,85)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1,25200,85)
```

3. 导出 onnx 模型

```shell
cd yolov5
python export.py --weights=yolov5s.pt --dynamic --simplify --include=onnx --opset=11
```

4. 复制模型并执行

```shell
cp yolov5/yolov5s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision

# 修改代码在 src/application/app_yolo.cpp: app_yolo 函数中, 使用 V5 的方式即可运行
# test(Yolo::Type::V5, TRT::Mode::FP32, "yolov5s");

make yolo -j64
```

</details>

<details>
<summary>YOLOv6支持</summary>

1. 下载 YOLOv6

```shell
git clone https://github.com/meituan/YOLOv6.git
```

2. 修改代码, 保证动态 batch，并去除 anchor 维度
```python
# ========== export_onnx.py ==========

# YOLOv6/deploy/ONNX/export_onnx.py第84行
# output_axes = {
#     'outputs': {0: 'batch'},
# }
# 修改为：

output_axes = {
    'output': {0: 'batch'},
}

# YOLOv6/deploy/ONNX/export_onnx.py第106行
# torch.onnx.export(model, img, f, verbose=False, opset_version=13,
#                     training=torch.onnx.TrainingMode.EVAL,
#                     do_constant_folding=True,
#                     input_names=['images'],
#                     output_names=['num_dets', 'det_boxes', 'det_scores', 'det_classes']
#                     if args.end2end else ['outputs'],
#                     dynamic_axes=dynamic_axes)
# 修改为：

torch.onnx.export(model, img, f, verbose=False, opset_version=13,
                    training=torch.onnx.TrainingMode.EVAL,
                    do_constant_folding=True,
                    input_names=['images'],
                    output_names=['num_dets', 'det_boxes', 'det_scores', 'det_classes']
                    if args.end2end else ['output'],
                    dynamic_axes=dynamic_axes)

# 根据不同的 head 去除 anchor 维度
# ========== effidehead_distill_ns.py ==========
# YOLOv6/yolov6/models/heads/effidehead_distill_ns.py第141行
# return torch.cat(
#     [
#         pred_bboxes,
#         torch.ones((b, pred_bboxes.shape[1], 1), device=pred_bboxes.device, dtype=pred_bboxes.dtype),
#         cls_score_list
#     ],
#     axis=-1)
# 修改为：
return torch.cat(
    [
        pred_bboxes,
        cls_score_list
    ],
    axis=-1)

# ========== effidehead_fuseab.py ==========
# YOLOv6/yolov6/models/heads/effidehead_fuseab.py第191行
# return torch.cat(
#     [
#         pred_bboxes,
#         torch.ones((b, pred_bboxes.shape[1], 1), device=pred_bboxes.device, dtype=pred_bboxes.dtype),
#         cls_score_list
#     ],
#     axis=-1)
# 修改为：
return torch.cat(
    [
        pred_bboxes,
        cls_score_list
    ],
    axis=-1)

# ========== effidehead_lite.py ==========
# YOLOv6/yolov6/models/heads/effidehead_lite.py第123行
# return torch.cat(
#     [
#         pred_bboxes,
#         torch.ones((b, pred_bboxes.shape[1], 1), device=pred_bboxes.device, dtype=pred_bboxes.dtype),
#         cls_score_list
#     ],
#     axis=-1)
# 修改为：
return torch.cat(
    [
        pred_bboxes,
        cls_score_list
    ],
    axis=-1)
```

3. 导出 onnx 模型

```shell
cd YOLOv6
python deploy/ONNX/export_onnx.py --weights yolov6s.pt --img 640 --dynamic-batch --simplify
```

4. 复制模型并执行

```shell
cp YOLOv6/yolov6s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision

# 修改代码在 src/application/app_yolo.cpp: app_yolo 函数中, 使用 V6 的方式即可运行
# test(Yolo::Type::V6, TRT::Mode::FP32, "yolov6s");

make yolo -j64
```
</details>

<details>
<summary>YOLOv7支持</summary>

1. 下载 YOLOv7

```shell
git clone https://github.com/WongKinYiu/yolov7.git
```

2. 导出 onnx 模型
```shell
python export.py --dynamic-batch --grid --simplify --weights=yolov7.pt
```

3. 复制模型并执行

```shell
cp yolov7/yolov7.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision

# 修改代码在 src/application/app_yolo.cpp: app_yolo 函数中, 使用 V7 的方式即可运行
# test(Yolo::Type::V7, TRT::Mode::FP32, "yolov7");

make yolo -j64
```

</details>

</details>

<a id="docs-yolov8" name="docs-yolov8"></a>

<details>
<summary><b>YOLOv8 系列</b> · Det / Cls / Seg / OBB / Pose</summary>

<details>
<summary>YOLOv8支持</summary>

1. 下载 YOLOv8

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码, 保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第72行，forward函数
# return y if self.export else (y, x)
# 修改为：

return y.permute(0, 2, 1) if self.export else (y, x)

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第323行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型, 在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
# ========== export.py ==========
from ultralytics import YOLO

model = YOLO("yolov8s.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolov8s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo -j64
```
</details>

<details>
<summary>YOLOv8-Cls支持</summary>

1. 下载 YOLOv8

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/engine/exporter.py第323行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    dynamic['output'] = {0: 'batch'}
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型, 在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
# ========== export.py ==========
from ultralytics import YOLO

model = YOLO("yolov8s-cls.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolov8s-cls.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_cls -j64
```
</details>

<details>
<summary>YOLOv8-Seg支持</summary>

1. 下载 YOLOv8

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码, 保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第106行，forward函数
# return (torch.cat([x, mc], 1), p) if self.export else (torch.cat([x[0], mc], 1), (x[1], mc, p))
# 修改为：

return (torch.cat([x, mc], 1).permute(0, 2, 1), p) if self.export else (torch.cat([x[0], mc], 1), (x[1], mc, p))

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第323行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型, 在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
# ========== export.py ==========
from ultralytics import YOLO

model = YOLO("yolov8s-seg.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolov8s-seg.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_seg -j64
```
</details>

<details>
<summary>YOLOv8-OBB支持</summary>

1. 下载 YOLOv8

```shell
glit clone https://github.com/ultralytics/ultralytics.git
cd ultralytics
git checkout tags/v8.1.0 -b v8.1.0
```

2. 修改代码, 保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第141行，forward函数
# return torch.cat([x, angle], 1) if self.export else (torch.cat([x[0], angle], 1), (x[1], angle))
# 修改为：

return torch.cat([x, angle], 1).permute(0, 2, 1) if self.export else (torch.cat([x[0], angle], 1), (x[1], angle))

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第353行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型, 在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
# ========== export.py ==========
from ultralytics import YOLO

model = YOLO("yolov8s-obb.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolov8s-obb.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_obb -j64
```

</details>

<details>
<summary>YOLOv8-Pose支持</summary>

1. 下载 YOLOv8

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码, 保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第130行，forward函数
# return torch.cat([x, pred_kpt], 1) if self.export else (torch.cat([x[0], pred_kpt], 1), (x[1], kpt))
# 修改为：

return torch.cat([x, pred_kpt], 1).permute(0, 2, 1) if self.export else (torch.cat([x[0], pred_kpt], 1), (x[1], kpt))

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第323行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    dynamic['output'] = {0: 'batch'}
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型, 在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
# ========== export.py ==========
from ultralytics import YOLO

model = YOLO("yolov8s-pose.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolov8s-pose.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_pose -j64
```
</details>

</details>

<a id="docs-yolo9-11" name="docs-yolo9-11"></a>

<details>
<summary><b>YOLOv9 / v10 / v11 系列</b> · YOLOv9 / v10 / YOLO11（含 Cls / Seg / OBB / Pose）</summary>

<details>
<summary>YOLOv9支持</summary>

1. 说明

本项目的 YOLOv9 部署实现并不是官方原版，而是采用的集成到 ultralytics 的 YOLOv9

2. 下载 YOLOv8

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

3. 修改代码, 保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第75行，forward函数
# return y if self.export else (y, x)
# 修改为：

return y.permute(0, 2, 1) if self.export else (y, x)

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第365行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1, 84, 8400)
```

4. 导出 onnx 模型, 在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
# ========== export.py ==========
from ultralytics import YOLO

model = YOLO("yolov9c.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

5. 复制模型并执行

```shell
cp ultralytics/yolov9c.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo -j64
```
</details>

<details>

<summary>YOLOv10支持</summary>

1. 前置条件

- **tensorRT >= 8.5**

2. 下载 YOLOv10

```shell
git clone https://github.com/THU-MIG/yolov10
```

3. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# yolov10-main/ultralytics/engine/exporter.py第323行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1, 84, 8400)
```

4. 导出 onnx 模型，在 yolov10-main 新建导出文件 `export.py` 内容如下

```python
from ultralytics import YOLO

model = YOLO("yolov10s.pt")

success = model.export(format="onnx", dynamic=True, simplify=True, opset=13)
```

```shell
cd yolov10-main
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp yolov10-main/yolov10s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 取消 build.sh 中 yolov10 engine 生成的注释
bash build.sh
```

6. 执行

```shell
make yolo -j64
```

</details>

<details>
<summary>YOLO11支持</summary>

1. 下载 YOLO11

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码，保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第68行，forward函数
# return y if self.export else (y, x)
# 修改为：

return y.permute(0, 2, 1) if self.export else (y, x)

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第400行
# output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
# 修改为：

output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch"}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型，在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO

model = YOLO("yolo11s.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolo11s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo -j64
```

</details>

<details>
<summary>YOLO11-Cls支持</summary>

1. 下载 YOLO11

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码，保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/engine/exporter.py第400行
# output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
# 修改为：

output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch"}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型，在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO

model = YOLO("yolo11s-cls.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolo11s-cls.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_cls -j64
```

</details>

<details>
<summary>YOLO11-Seg支持</summary>

1. 下载 YOLO11

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码，保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第186行，forward函数
# return (torch.cat([x, mc], 1), p) if self.export else (torch.cat([x[0], mc], 1), (x[1], mc, p))
# 修改为：

return (torch.cat([x, mc], 1).permute(0, 2, 1), p) if self.export else (torch.cat([x[0], mc], 1), (x[1], mc, p))

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第400行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型，在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO

model = YOLO("yolo11s-seg.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolo11s-seg.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_seg -j64
```

</details>

<details>
<summary>YOLO11-OBB支持</summary>

1. 下载 YOLO11

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码，保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第212行，forward函数
# return torch.cat([x, angle], 1) if self.export else (torch.cat([x[0], angle], 1), (x[1], angle))
# 修改为：

return torch.cat([x, angle], 1).permute(0, 2, 1) if self.export else (torch.cat([x[0], angle], 1), (x[1], angle))

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第400行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型，在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO

model = YOLO("yolo11s-obb.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolo11s-obb.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_obb -j64
```

</details>

<details>
<summary>YOLO11-Pose支持</summary>

1. 下载 YOLO11

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码，保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第239行，forward函数
# return torch.cat([x, pred_kpt], 1) if self.export else (torch.cat([x[0], pred_kpt], 1), (x[1], kpt))
# 修改为：

return torch.cat([x, pred_kpt], 1).permute(0, 2, 1) if self.export else (torch.cat([x[0], pred_kpt], 1), (x[1], kpt))

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第400行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    dynamic['output'] = {0: 'batch'}
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型，在 ultralytics-main 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO

model = YOLO("yolo11s-pose.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolo11s-pose.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_pose -j64
```

</details>

</details>

<a id="docs-yolo12-13" name="docs-yolo12-13"></a>

<details>
<summary><b>YOLOv12 / v13</b> · YOLOv12 / YOLOv13 检测模型</summary>

<details>
<summary>YOLOv12支持</summary>

1. 下载 YOLOv12

```shell
git clone https://github.com/sunsmarterjie/yolov12
```

2. 修改代码，保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第74行，forward函数
# return y if self.export else (y, x)
# 修改为：

return y.permute(0, 2, 1) if self.export else (y, x)

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第499行
# output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
# 修改为：

output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch"}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型，在 yolov12 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO

model = YOLO('yolov12s.pt')

model.export(format="onnx", dynamic=True)
```

```shell
cd yolov12
python export.py
```

4. 复制模型并执行

```shell
cp yolov12/yolov12s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo -j64
```

</details>

<details>
<summary>YOLOv13支持</summary>

1. 环境搭建

```shell
git clone https://github.com/iMoonLab/yolov13.git
cd yolov13
wget https://github.com/Dao-AILab/flash-attention/releases/download/v2.7.3/flash_attn-2.7.3+cu11torch2.2cxx11abiFALSE-cp311-cp311-linux_x86_64.whl
conda create -n yolov13 python=3.11
conda activate yolov13
pip install -r requirements.txt
pip install -e .
```

2. 修改代码，保证动态 batch

```python
# ========== head.py ==========

# ultralytics/nn/modules/head.py第74行，forward函数
# return y if self.export else (y, x)
# 修改为：

return y.permute(0, 2, 1) if self.export else (y, x)

# ========== exporter.py ==========

# ultralytics/engine/exporter.py第499行
# output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
# 修改为：

output_names = ["output0", "output1"] if isinstance(self.model, SegmentationModel) else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch"}  # shape(1, 84, 8400)
```

3. 导出 onnx 模型，在 yolov13 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO
model = YOLO('yolov13s.pt')
model.export(format="onnx", dynamic=True)
```

```shell
cd yolov13
conda activate yolov13
python export.py
```

4. 复制模型并执行

```shell
cp yolov13/yolov13s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo -j64
```

</details>

</details>

<a id="docs-yolo26" name="docs-yolo26"></a>

<details>
<summary><b>YOLO26 系列</b> · Det / Cls / Seg / OBB / Pose / Sem / Depth</summary>

<details>

<summary>YOLO26支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. 下载 YOLO26

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

3. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/ultralytics/engine/exporter.py第687行
# output_names = ["output0", "output1"] if self.model.task == "segment" else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
#     if self.args.nms:  # only batch size is dynamic with NMS
#         dynamic["output0"].pop(2)
# 修改为：

output_names = ["output0", "output1"] if self.model.task == "segment" else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output"] = {0: "batch"}  # shape(1, 84, 8400)
    if self.args.nms:  # only batch size is dynamic with NMS
        dynamic["output0"].pop(2)
```

4. 导出 onnx 模型，在 ultralytics 新建导出文件 `export.py` 内容如下

```python
from ultralytics import YOLO

model = YOLO("yolo26s.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp ultralytics/yolo26s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 取消 build.sh 中 yolo26 engine 生成的注释
bash build.sh
```

6. 执行

```shell
make yolo -j64
```

**Note**：YOLO26 和 YOLOv10 类似，都是 anchor-free 的模型，无 NMS 后处理，所以部署流程完全可以参考 YOLOv10，甚至用同一套推理代码

</details>

<details>
<summary>YOLO26-Cls支持</summary>

1. 下载 YOLO26

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码，保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/ultralytics/engine/exporter.py第687行
# output_names = ["output0", "output1"] if self.model.task == "segment" else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
#     if self.args.nms:  # only batch size is dynamic with NMS
#         dynamic["output0"].pop(2)
# 修改为：

output_names = ["output0", "output1"] if self.model.task == "segment" else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    dynamic['output'] = {0: 'batch'}
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
    if self.args.nms:  # only batch size is dynamic with NMS
        dynamic["output0"].pop(2)
```

3. 导出 onnx 模型，在 ultralytics 新建导出文件 `export.py` 内容如下：

```python
from ultralytics import YOLO

model = YOLO("yolo26s-cls.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolo26s-cls.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision
make yolo_cls -j64
```

</details>

<details>

<summary>YOLO26-Seg支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. 下载 YOLO26

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

3. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/ultralytics/engine/exporter.py第687行
# output_names = ["output0", "output1"] if self.model.task == "segment" else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
#     if self.args.nms:  # only batch size is dynamic with NMS
#         dynamic["output0"].pop(2)
# 修改为：

output_names = ["output0", "output1"] if self.model.task == "segment" else ["output0"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
    if self.args.nms:  # only batch size is dynamic with NMS
        dynamic["output0"].pop(2)
```

4. 导出 onnx 模型，在 ultralytics 新建导出文件 `export.py` 内容如下

```python
from ultralytics import YOLO

model = YOLO("yolo26s-seg.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp ultralytics/yolo26s-seg.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 取消 build.sh 中 yolo26-seg engine 生成的注释
bash build.sh
```

6. 执行

```shell
make yolo_seg -j64
```

</details>

<details>

<summary>YOLO26-OBB支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. 下载 YOLO26

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

3. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/ultralytics/engine/exporter.py第687行
# output_names = ["output0", "output1"] if self.model.task == "segment" else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
#     if self.args.nms:  # only batch size is dynamic with NMS
#         dynamic["output0"].pop(2)
# 修改为：

output_names = ["output0", "output1"] if self.model.task == "segment" else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    dynamic["output"] = {0: "batch"}
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
    if self.args.nms:  # only batch size is dynamic with NMS
        dynamic["output0"].pop(2)
```

4. 导出 onnx 模型，在 ultralytics 新建导出文件 `export.py` 内容如下

```python
from ultralytics import YOLO

model = YOLO("yolo26s-obb.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp ultralytics/yolo26s-obb.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 取消 build.sh 中 yolo26-obb engine 生成的注释
bash build.sh
```

6. 执行

```shell
make yolo_obb -j64
```

</details>

<details>

<summary>YOLO26-Pose支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. 下载 YOLO26

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

3. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/ultralytics/engine/exporter.py第687行
# output_names = ["output0", "output1"] if self.model.task == "segment" else ["output0"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
#         dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
#     if self.args.nms:  # only batch size is dynamic with NMS
#         dynamic["output0"].pop(2)
# 修改为：

output_names = ["output0", "output1"] if self.model.task == "segment" else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    dynamic["output"] = {0: "batch"}
    if isinstance(self.model, SegmentationModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 116, 8400)
        dynamic["output1"] = {0: "batch", 2: "mask_height", 3: "mask_width"}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic["output0"] = {0: "batch", 2: "anchors"}  # shape(1, 84, 8400)
    if self.args.nms:  # only batch size is dynamic with NMS
        dynamic["output0"].pop(2)
```

4. 导出 onnx 模型，在 ultralytics 新建导出文件 `export.py` 内容如下

```python
from ultralytics import YOLO

model = YOLO("yolo26s-pose.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp ultralytics/yolo26s-pose.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 取消 build.sh 中 yolo26-pose engine 生成的注释
bash build.sh
```

6. 执行

```shell
make yolo_pose -j64
```

</details>

<details>

<summary>YOLO26-Sem支持</summary>

1. 下载 YOLO26

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

2. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/engine/exporter.py 第 638 行
# output_names = ["output0", "output1"] if self.model.task == "segment" else ["output1"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
# 修改为：

output_names = ["output0", "output1"] if self.model.task == "segment" else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
```

3. 导出 onnx 模型，在 ultralytics 新建导出文件 `export.py` 内容如下

```python
from ultralytics import YOLO

# Load a model
model = YOLO("yolo26s-sem.pt")  # load an official model

# Export the model
model.export(format="onnx", imgsz=(512, 1024), dynamic=True, simplify=True)
```

```shell
cd ultralytics
python export.py
```

4. 复制模型并执行

```shell
cp ultralytics/yolo26s-sem.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
make yolo_sem -j64
```

</details>

<details>

<summary>YOLO26-Depth支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. 下载 YOLO26

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

3. 确认导出动态 batch

```python
# ========== exporter.py ==========

# ultralytics/engine/exporter.py 第 1152 行
# output_names = ["output0", "output1"] if self.model.task == "segment" else ["output1"]
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {"images": {0: "batch", 2: "height", 3: "width"}}  # shape(1,3,640,640)
#     ...
#     elif isinstance(self.model, DepthModel):
#         dynamic["output0"] = {0: "batch", 2: "height", 3: "width"}  # shape(1,1,640,640) dense map, not anchors
# 修改为：

output_names = ["output0", "output1"] if self.model.task == "segment" else ["output"]
dynamic = self.args.dynamic
if dynamic:
    dynamic = {"images": {0: "batch"}}  # shape(1,3,640,640)
    ...
    elif isinstance(self.model, DepthModel):
        dynamic["output"] = {0: "batch"}  # shape(1,1,640,640) dense map, not anchors
```

4. 导出 onnx 模型，在 ultralytics 新建导出文件 `export.py` 内容如下

```python
from ultralytics import YOLO

# Load a model
model = YOLO("yolo26s-depth.pt")  # load an official model

# Export the model
model.export(format="onnx", imgsz=(768, 768), dynamic=True, simplify=True)
```

```shell
cd ultralytics
python export.py
```

5. 复制模型并执行

```shell
cp ultralytics/yolo26s-depth.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
make yolo_depth -j64
```

首次运行会自动由 `TRT::compile` 生成 `yolo26s-depth.FP16.trtmodel`（768 输入、456 层，首次编译约需数分钟，之后直接复用），无需 `trtexec` 脚本。结果保存在 `yolo26s-depth_FP16_result/`：

- `*_depth.jpg`：Spectral_r 视差着色图（近处暖色、远处冷色）
- `*_metric.jpg`：固定 0~20m 量程的 inferno 米制深度图
- `*_overlay.jpg`：jet 深度热力图与原图叠加
- `*_depth.tiff`：float32 米制深度原始数据，便于数值验证

如需单图或视频演示，取消 `src/application/app_yolo_depth.cpp` 中 `test_single_image()` / `test_video()` 的注释即可：单图输出 `Result-YoloDepth.jpg`（原图 | 深度 | 叠加）和 `Result-YoloDepth.tiff`，视频输出 `result_yolo_depth.mp4`。

注意：YOLO26-Depth 的预处理是直接拉伸到 768x768（`scale_fill=True`），**不是 letterbox**，也没有 114 灰边填充；归一化仅为 `/255`。ONNX 输出已经是米制深度，C++ 端只需做 `align_corners=True` 的 bilinear 缩放到原图分辨率。

</details>

</details>

<a id="docs-yolo-gpuptr" name="docs-yolo-gpuptr"></a>

<details>
<summary><b>工程能力</b> · YOLO GPU 指针输入（yolo_gpuptr）</summary>

复用 YOLO 系列模型与 decode/NMS kernel，输入可直接使用 GPU 显存指针，省去 CPU↔GPU 拷贝，适合硬件解码器、相机 SDK 或上游 CUDA 管线。

**支持的输入（`YoloGPUPtr::Image`）**

| 类型 | 说明 |
|---|---|
| `CVMat` | 普通 CPU 图像（与原有 API 一致） |
| `GPUBGR` | GPU 上的 BGR 指针，支持 `linesize` 行对齐 |
| `GPUYUVNV12` | GPU 上的 NV12，GPU 内转 BGR，支持 `linesize` 行对齐 |

- 传入生产帧的 `cudaStream` 可与上游管线共用；`engine->stream()` 返回引擎流，便于串联/同步；
- 输入与引擎不在同一张卡时自动 `cudaMemcpyPeerAsync`；
- CPU 帧需要上传时，建议 `cudaMallocHost` pinned staging + 异步拷贝并与推理重叠；能拿到硬件解码器/相机的 GPU 指针（BGR/NV12）时无需上传；
- 输出仍为 host 侧 `BoxArray`（输入侧零拷贝）。

```cpp
auto engine = YoloGPUPtr::create_infer("yolo26s.FP32.trtmodel", YoloGPUPtr::Type::YOLO26, 0);
auto boxes = engine->commit(YoloGPUPtr::Image(
    device_bgr_ptr, width, height, linesize, device_id, stream,
    YoloGPUPtr::ImageType::GPUBGR
)).get();
```

运行（首次自动构建引擎，入口会对比 CPU / GPUBGR / NV12 三种输入的检测结果）：

```shell
make yolo_gpuptr -j64
```

</details>

<a id="docs-concurrency" name="docs-concurrency"></a>

<details>
<summary><b>工程能力</b> · 并发与多线程（yolo_multi_thread）</summary>

可运行示例：`src/application/app_yolo_multi_thread.cpp`，同一次运行中对比三种方式（需先在 `workspace/` 准备 `yolo26s.onnx`；首次会自动构建 `yolo26s.FP32.trtmodel`，导出步骤见 [YOLO26](#docs-yolo26)）：

- **单实例 + 批处理**：`engine->commits(images)`，内部 worker/tensor 池让预处理与推理重叠，实现最简单、显存最省（推荐默认起点）；吞吐收益随模型/引擎 profile 变化，以示例实测为准；
- **单实例 + 多线程提交**：多个线程共享一个 `Infer`，`commit()` 线程安全，但预处理在调用线程执行，排队会拉高单请求延迟；
- **实例池**：每线程一个实例，实例串行创建；适合多路流/延迟隔离，显存与 engine ×N（消费级卡建议 2–4 个）。

```shell
make yolo_multi_thread -j64
```

要点：

- 不要为每张图/每个线程各建引擎；多实例时用较小的 max batch，避免按 16 预留显存；
- **线程安全边界**：`Yolo::Infer` 等应用层实例可多线程 `commit()`；底层 `TRT::Infer` 持有单个 execution context/stream，不是线程安全的，需每线程一个实例或自行加锁；销毁前先停止所有提交线程；
- 输入优先 GPU 指针（见 [GPU 指针输入](#docs-yolo-gpuptr)）；CPU 上传用 pinned + 异步重叠；
- 多进程适合 Python/GIL 或故障隔离；多 GPU 用 `create_multi_gpu_infer()`；
- 以吞吐 + p99 延迟评估，不要只看 `nvidia-smi` 利用率。

</details>

<a id="docs-nanodet" name="docs-nanodet"></a>

<details>
<summary><b>轻量检测</b> · NanoDet</summary>

<details>
<summary>NanoDet支持</summary>

1. 前置条件

- **TensorRT >= 8.6**
- Python 3.11、PyTorch >= 1.10（本项目验证环境为 PyTorch 2.2.2）
- `onnx`、`onnxsim`、`opencv-python`
- 以下流程在 **NanoDet-Plus-m-416（COCO，80 类）** 上验证。

2. 下载 NanoDet 与权重

```shell
git clone https://github.com/RangiLyu/nanodet.git
cd nanodet
mkdir -p checkpoints
wget https://github.com/RangiLyu/nanodet/releases/download/v1.0.0-alpha-1/nanodet-plus-m_416_checkpoint.ckpt \
  -O checkpoints/nanodet-plus-m_416_checkpoint.ckpt
```

3. 安装环境

```shell
conda create -n nanodet python=3.11.9 -y
conda activate nanodet
pip install -r requirements.txt
pip install onnx onnxsim
```

> 官方 `requirements.txt` 将 torch 限制在 `<2.0`。如果使用 torch >= 2.0（例如本项目验证用的 2.2.2），需要对下面的 `collate.py` 做兼容补丁；使用官方 torch 1.x 时可跳过该补丁。

4. 兼容性与动态 batch 修改

**（1）torch >= 2.0 兼容**：`nanodet/data/collate.py`

```python
try:
    from torch._six import string_classes
except ImportError:  # torch >= 2.0 removed torch._six
    string_classes = str
```

**（2）动态 batch 导出**：`nanodet/model/backbone/shufflenetv2.py` 的 `channel_shuffle`

```python
def channel_shuffle(x, groups):
    _, num_channels, height, width = x.data.size()
    channels_per_group = num_channels // groups

    # 用 -1 推断 batch，避免 ONNX Reshape 把 batch 固化成 1
    x = x.view(-1, groups, channels_per_group, height, width)
    x = torch.transpose(x, 1, 2).contiguous()
    x = x.view(-1, num_channels, height, width)
    return x
```

5. 导出 ONNX

NanoDet 官方 `tools/export_onnx.py` 只导出原始 head 输出。这里导出一个更适合部署的 **yolo84** 格式：DFL/bbox 已在 ONNX 内完成，输出与 YOLOv8 的 `[cx,cy,w,h,80类]` 布局一致。

在 nanodet 根目录新建 `export.py`：

```python
import math

import torch
import torch.nn as nn

from nanodet.model.arch import build_model
from nanodet.util import Logger, cfg, load_config, load_model_weight


class NanoDetYolo84(nn.Module):
    """输出 [N, P, 84] = cx, cy, w, h, 80 class scores (sigmoid)."""

    def __init__(self, model, input_size=(416, 416)):
        super().__init__()
        self.model = model
        head = model.head
        self.num_classes = head.num_classes
        self.reg_max = head.reg_max
        self.input_w, self.input_h = input_size

        centers, strides = [], []
        for stride in head.strides:
            fh = math.ceil(self.input_h / stride)
            fw = math.ceil(self.input_w / stride)
            y, x = torch.meshgrid(
                torch.arange(fh, dtype=torch.float32) * stride,
                torch.arange(fw, dtype=torch.float32) * stride,
                indexing="ij",
            )
            centers.append(torch.stack([x.flatten(), y.flatten()], dim=-1))
            strides.append(torch.full((fh * fw, 4), float(stride)))

        self.register_buffer("centers", torch.cat(centers, dim=0))
        self.register_buffer("strides", torch.cat(strides, dim=0))
        self.register_buffer(
            "project", torch.linspace(0, self.reg_max, self.reg_max + 1)
        )
        self.num_points = self.centers.shape[0]

    def forward(self, images):
        # 导出时 head 走 _forward_onnx 分支，class 分数已经 sigmoid
        raw = self.model(images)  # [N, P, 80 + 4*(reg_max+1)]
        n = raw.shape[0]
        p = self.num_points

        cls = raw[..., : self.num_classes]
        reg = raw[..., self.num_classes :].reshape(n, p, 4, self.reg_max + 1)

        # DFL: 8-bin softmax + 期望
        dis = torch.nn.functional.linear(reg.softmax(dim=-1), self.project)
        dis = dis * self.strides

        cx = self.centers[:, 0]
        cy = self.centers[:, 1]
        x1 = (cx - dis[..., 0]).clamp(0, self.input_w)
        y1 = (cy - dis[..., 1]).clamp(0, self.input_h)
        x2 = (cx + dis[..., 2]).clamp(0, self.input_w)
        y2 = (cy + dis[..., 3]).clamp(0, self.input_h)

        # 输出为 YOLO 风格 [cx, cy, w, h, classes]
        cx2 = (x1 + x2) * 0.5
        cy2 = (y1 + y2) * 0.5
        boxes = torch.stack([cx2, cy2, x2 - x1, y2 - y1], dim=-1)
        out = torch.cat([boxes, cls], dim=-1)

        # 固定输出后两维，避免 onnxsim 推成符号维
        return out.reshape(images.shape[0], p, self.num_classes + 4)


load_config(cfg, "config/nanodet-plus-m_416.yml")
logger = Logger(0, "workspace/export_logs", False)
model = build_model(cfg.model)
checkpoint = torch.load(
    "checkpoints/nanodet-plus-m_416_checkpoint.ckpt", map_location="cpu"
)
load_model_weight(model, checkpoint, logger)
model.eval()

export_model = NanoDetYolo84(model, (416, 416)).eval()
dummy = torch.randn(1, 3, 416, 416)

torch.onnx.export(
    export_model,
    dummy,
    "nanodet-plus-m_416.onnx",
    input_names=["images"],
    output_names=["output"],
    dynamic_axes={"images": {0: "N"}, "output": {0: "N"}},
    opset_version=11,
    verbose=False,
    do_constant_folding=True,
)
```

```shell
cd nanodet
python export.py
```

输出 `nanodet-plus-m_416.onnx`。

6. 模型 I/O

| 名称 | 类型 | 形状 | 说明 |
|---|---|---|---|
| `images` | float32 | `[N, 3, 416, 416]` | BGR、归一化后输入 |
| `output` | float32 | `[N, 3598, 84]` | `cx, cy, w, h, 80 类分数` |

- `3598 = 52² + 26² + 13² + 7²`，对应 stride 8/16/32/64；
- 类别分数已 sigmoid；
- DFL 已在 ONNX 内完成；
- 坐标位于 416×416 输入图坐标系，已 clamp 到 `[0,416]`；
- 不含 NMS，NMS 在 C++/TensorRT 端执行。

7. 完整 ONNX 推理脚本

下面脚本可以直接运行，依赖 `opencv-python`、`numpy`、`onnxruntime`：

```python
"""
NanoDet-Plus 极简 ONNX 推理脚本（yolo84 输出，供 C++ 移植对照）.

模型:
    nanodet-plus-m_416.onnx
    input  : images  float32 [1, 3, 416, 416]
    output : [1, 3598, 84] = cx, cy, w, h, 80 class scores
             类别分数已 sigmoid；DFL 已在 ONNX 图内完成
             坐标位于 416x416 输入图坐标系

预处理（与 NanoDet 官方 keep_ratio=False 配置一致）:
    1. cv2.imread 读入 BGR
    2. 各向异性缩放 (W,H) -> (416,416)（无 letterbox / padding）
    3. 保持 BGR，/255，按 BGR 顺序减均值除标准差
       注意：不能做 BGR->RGB
    4. HWC -> CHW -> [1,3,416,416]

后处理:
    1. 遍历 3598 个点，取 80 类 argmax -> label / confidence
    2. conf 过滤，cxcywh -> xyxy
    3. 用预处理矩阵的逆矩阵映射回原图
    4. 按类别做 NMS（IoU 0.6，最多 100 个）
"""

import cv2
import numpy as np
import onnxruntime as ort

INPUT_SIZE = 416
ONNX_PATH = "nanodet-plus-m_416.onnx"
IMAGE_PATH = "../car.jpg"
OUTPUT_PATH = "infer_onnx.jpg"
CONF_THRES = 0.35
IOU_THRES = 0.6
MAX_DET = 100

MEAN = np.array([103.53, 116.28, 123.675], dtype=np.float32)  # BGR
STD = np.array([57.375, 57.12, 58.395], dtype=np.float32)  # BGR

COCO_NAMES = [
    "person", "bicycle", "car", "motorcycle", "airplane", "bus", "train", "truck",
    "boat", "traffic light", "fire hydrant", "stop sign", "parking meter", "bench",
    "bird", "cat", "dog", "horse", "sheep", "cow", "elephant", "bear", "zebra",
    "giraffe", "backpack", "umbrella", "handbag", "tie", "suitcase", "frisbee",
    "skis", "snowboard", "sports ball", "kite", "baseball bat", "baseball glove",
    "skateboard", "surfboard", "tennis racket", "bottle", "wine glass", "cup",
    "fork", "knife", "spoon", "bowl", "banana", "apple", "sandwich", "orange",
    "broccoli", "carrot", "hot dog", "pizza", "donut", "cake", "chair", "couch",
    "potted plant", "bed", "dining table", "toilet", "tv", "laptop", "mouse",
    "remote", "keyboard", "cell phone", "microwave", "oven", "toaster", "sink",
    "refrigerator", "book", "clock", "vase", "scissors", "teddy bear", "hair drier",
    "toothbrush",
]


def preprocess(image, dst_size=INPUT_SIZE):
    height, width = image.shape[:2]

    # 官方 keep_ratio=False：x/y 各自缩放，无 padding
    scale_x = dst_size / width
    scale_y = dst_size / height
    M = np.array([[scale_x, 0, 0], [0, scale_y, 0]], dtype=np.float32)

    img_pre = cv2.warpAffine(
        image, M, (dst_size, dst_size),
        flags=cv2.INTER_LINEAR,
        borderMode=cv2.BORDER_CONSTANT,
    )
    IM = cv2.invertAffineTransform(M)  # 后处理映射回原图

    # 官方实现: (img/255 - mean/255) / (std/255) == (img - mean) / std
    img_pre = (img_pre.astype(np.float32) - MEAN) / STD  # 保持 BGR，不做 RGB 转换
    img_pre = img_pre.transpose(2, 0, 1)[None]  # [1,3,416,416]
    return img_pre, IM


def iou(box1, box2):
    left = max(box1[0], box2[0])
    top = max(box1[1], box2[1])
    right = min(box1[2], box2[2])
    bottom = min(box1[3], box2[3])
    cross = max(right - left, 0) * max(bottom - top, 0)
    area1 = (box1[2] - box1[0]) * (box1[3] - box1[1])
    area2 = (box2[2] - box2[0]) * (box2[3] - box2[1])
    union = area1 + area2 - cross
    return 0 if cross == 0 or union == 0 else cross / union


def NMS(boxes, iou_thres):
    remove = [False] * len(boxes)
    keep = []
    for i, ibox in enumerate(boxes):
        if remove[i]:
            continue
        keep.append(ibox)
        for j in range(i + 1, len(boxes)):
            if remove[j]:
                continue
            jbox = boxes[j]
            if ibox[5] != jbox[5]:  # NanoDet 官方 NMS 按类别
                continue
            if iou(ibox, jbox) > iou_thres:
                remove[j] = True
        if len(keep) >= MAX_DET:
            break
    return keep


def postprocess(pred, IM, img_shape, conf_thres=CONF_THRES, iou_thres=IOU_THRES):
    height, width = img_shape[:2]
    boxes = []

    for item in pred[0]:
        # item: [cx, cy, w, h, class_0 ... class_79]
        cx, cy, w, h = item[:4]
        label = int(item[4:].argmax())
        confidence = float(item[4 + label])
        if confidence < conf_thres:
            continue

        left = cx - w * 0.5
        top = cy - h * 0.5
        right = cx + w * 0.5
        bottom = cy + h * 0.5

        # 416 输入坐标 -> 原图坐标
        left = IM[0, 0] * left + IM[0, 2]
        right = IM[0, 0] * right + IM[0, 2]
        top = IM[1, 1] * top + IM[1, 2]
        bottom = IM[1, 1] * bottom + IM[1, 2]

        left = float(np.clip(left, 0, width))
        right = float(np.clip(right, 0, width))
        top = float(np.clip(top, 0, height))
        bottom = float(np.clip(bottom, 0, height))

        boxes.append([left, top, right, bottom, confidence, label])

    boxes = sorted(boxes, key=lambda x: x[4], reverse=True)
    return NMS(boxes, iou_thres)


def hsv2bgr(h, s, v):
    h_i = int(h * 6)
    f = h * 6 - h_i
    p = v * (1 - s)
    q = v * (1 - f * s)
    t = v * (1 - (1 - f) * s)
    r, g, b = 0, 0, 0
    if h_i == 0:
        r, g, b = v, t, p
    elif h_i == 1:
        r, g, b = q, v, p
    elif h_i == 2:
        r, g, b = p, v, t
    elif h_i == 3:
        r, g, b = p, q, v
    elif h_i == 4:
        r, g, b = t, p, v
    elif h_i == 5:
        r, g, b = v, p, q
    return int(b * 255), int(g * 255), int(r * 255)


def random_color(label):
    h_plane = (((label << 2) ^ 0x937151) % 100) / 100.0
    s_plane = (((label << 3) ^ 0x315793) % 100) / 100.0
    return hsv2bgr(h_plane, s_plane, 1)


if __name__ == "__main__":
    image = cv2.imread(IMAGE_PATH)
    assert image is not None, f"cannot read {IMAGE_PATH}"

    img_pre, IM = preprocess(image)

    session = ort.InferenceSession(ONNX_PATH, providers=["CPUExecutionProvider"])
    pred = session.run(None, {"images": img_pre})[0]  # [1, 3598, 84]

    boxes = postprocess(pred, IM, image.shape)

    for obj in boxes:
        left, top, right, bottom = int(obj[0]), int(obj[1]), int(obj[2]), int(obj[3])
        confidence, label = float(obj[4]), int(obj[5])
        color = random_color(label)
        cv2.rectangle(image, (left, top), (right, bottom), color, 2, cv2.LINE_AA)
        caption = f"{COCO_NAMES[label]} {confidence:.2f}"
        w, _ = cv2.getTextSize(caption, 0, 1, 2)[0]
        cv2.rectangle(image, (left - 3, top - 33), (left + w + 10, top), color, -1)
        cv2.putText(image, caption, (left, top - 5), 0, 1, (0, 0, 0), 2, 16)

    cv2.imwrite(OUTPUT_PATH, image)
    print(f"{len(boxes)} detections saved to {OUTPUT_PATH}")
```

8. 前后处理要点

**预处理**

- `cv2.imread` 读入 **BGR**，不要转 RGB；
- `warpAffine` 各向异性缩放到 416×416（无 letterbox、无 padding）：
  `scale_x = 416 / W`，`scale_y = 416 / H`；
- 在 0~255 图像上直接做 `(img - mean) / std`，mean/std 均为 **BGR 顺序**：
  `[103.53, 116.28, 123.675]`、`[57.375, 57.12, 58.395]`；
- HWC → CHW → `[1,3,416,416]`。

**后处理**

- 输出 `[1,3598,84]`：前 4 列 `cx,cy,w,h`，后 80 列类别分数（已 sigmoid）；
- `label = argmax(classes)`，`confidence = classes[label]`，按 `conf_thres` 过滤
  （展示常用 0.35；官方 NMS 入口阈值为 0.05）；
- `cxcywh → xyxy`，用预处理矩阵的逆矩阵映射回原图，并 clip 到图像边界；
- 按 confidence 降序，**每类 NMS**（IoU=0.6，最多 100 个）；
- ONNX 已完成 DFL 和 sigmoid，C++ 端不需要重复实现。

9. engine 生成

```shell
cp nanodet-plus-m_416.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 在 build.sh 中追加（动态 batch）
${TRTEXEC} --onnx=nanodet-plus-m_416.onnx \
  --minShapes=images:1x3x416x416 \
  --optShapes=images:1x3x416x416 \
  --maxShapes=images:16x3x416x416 \
  --saveEngine=nanodet-plus-m_416.FP32.trtmodel
```

- FP16 可选：追加 `--fp16`；若精度异常改用 FP32。
- 输出 `output: [1, 3598, 84]`。

10. 执行

```shell
make nanodet -j64
```

首次运行会自动由 `nanodet-plus-m_416.onnx` 构建 `workspace/nanodet-plus-m_416.FP32.trtmodel`（max batch 16），推理结果保存到 `workspace/nanodet-plus-m_416_NanoDet_FP32_result/`。默认 FP32；如需 FP16，可取消 `src/application/app_nanodet.cpp` 中 `TRT::Mode::FP16` 的注释（需删除旧引擎重新生成）。本机 A30 / TRT 10.16.1 实测 FP16 与 FP32 检出结果一致，约 0.69 ms/图。

**实现说明**：C++ 推理任务位于 `src/application/app_nanodet`：
- 预处理：BGR 经 warpAffine 各向异性缩放到 416×416，直接 `(x - mean)/std`（mean/std 为 BGR 顺序，不做 RGB 转换）；
- 后处理：复用 YOLOv8 风格的 decode（80 类 argmax、`cxcywh → xyxy`），按类别 NMS（IoU=0.6）；
- **不需要 DFL、不需要 sigmoid**（ONNX 已处理）；坐标在 kernel 内按 `W/416`、`H/416` 映射回原图并裁剪。

11. 验证结果

- ONNX vs 官方 PyTorch（`conf >= 0.35`）：5 vs 5 个检测；
- 类别分数最大差：0；
- 框最大差：≤ 0.034 px；

</details>

</details>

<a id="docs-detr" name="docs-detr"></a>

<details>
<summary><b>DETR 系列</b> · RT-DETR / RF-DETR / D-FINE / H2-DETR</summary>

<details>
<summary>RT-DETR支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. 下载 YOLOv8

```shell
git clone https://github.com/ultralytics/ultralytics.git
```

3. 修改代码, 保证动态 batch

```python
# ========== exporter.py ==========

# ultralytics/engine/exporter.py第323行
# output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output0']
# dynamic = self.args.dynamic
# if dynamic:
#     dynamic = {'images': {0: 'batch', 2: 'height', 3: 'width'}}  # shape(1,3,640,640)
#     if isinstance(self.model, SegmentationModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
#         dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
#     elif isinstance(self.model, DetectionModel):
#         dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 84, 8400)
# 修改为：

output_names = ['output0', 'output1'] if isinstance(self.model, SegmentationModel) else ['output']
dynamic = self.args.dynamic
if dynamic:
    dynamic = {'images': {0: 'batch'}}  # shape(1,3,640,640)
    if isinstance(self.model, SegmentationModel):
        dynamic['output0'] = {0: 'batch', 2: 'anchors'}  # shape(1, 116, 8400)
        dynamic['output1'] = {0: 'batch', 2: 'mask_height', 3: 'mask_width'}  # shape(1,32,160,160)
    elif isinstance(self.model, DetectionModel):
        dynamic['output'] = {0: 'batch'}  # shape(1, 84, 8400)
```

4. 导出 onnx 模型，在 ultralytics-main 新建导出文件 `export.py` 内容如下（可能会由于 torch 版本问题导出失败, 具体可参考 [#6144](https://github.com/ultralytics/ultralytics/issues/6144)）

```python
from ultralytics import RTDETR

model = RTDETR("rtdetr-l.pt")

success = model.export(format="onnx", dynamic=True, simplify=True)
```

```shell
cd ultralytics-main
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp ultralytics/yolov8s.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
bash build.sh
```

6. 执行

```shell
make rtdetr -j64
```

</details>

<details>
<summary>RF-DETR支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. 下载 RF-DETR

```shell
git clone https://github.com/roboflow/rf-detr.git
```

3. 修改代码，将后处理塞进 ONNX 计算图

- **step 1.** 在 `rf-detr/src/rfdetr/export/_onnx` 文件夹下新建 **post_process.py**，内容如下：

```python
# ------------------------------------------------------------------------
# RF-DETR
# Copyright (c) 2025 Roboflow. All Rights Reserved.
# Licensed under the Apache License, Version 2.0 [see LICENSE for details]
# ------------------------------------------------------------------------
"""Lightweight wrapper that embeds post-processing into the ONNX graph for deployment."""

import torch
from torch import nn
class ExportPostProcessor(nn.Module):
    """Wraps the raw LWDETR model so that sigmoid + argmax + merge are part of the ONNX graph.

    The wrapped model's ``forward()`` produces a single tensor that is ready for threshold filtering
    at the caller side — no additional CUDA kernels are needed for post-processing.

    Input:
        images: (B, 3, H, W) float32, already resized and normalized.

    Output:
        output: (B, 300, 6) where the last dim is ``[cx, cy, w, h, confidence, class_id]``.
    """

    def __init__(self, model: nn.Module) -> None:
        super().__init__()
        self.model = model

    def forward(self, images: torch.Tensor) -> torch.Tensor:
        outputs = self.model(images)

        # forward_export() returns a tuple (boxes, logits, ...); standard forward() returns a dict.
        if isinstance(outputs, tuple):
            pred_boxes = outputs[0]
            pred_logits = outputs[1]
        else:
            pred_boxes = outputs["pred_boxes"]
            pred_logits = outputs["pred_logits"]

        # Sigmoid → per-query argmax to select the best class.
        probs = pred_logits.sigmoid()           # (B, 300, 91)
        scores, labels = probs.max(dim=-1)       # (B, 300), (B, 300)
        labels = labels.float().unsqueeze(-1)    # (B, 300, 1)
        scores = scores.unsqueeze(-1)            # (B, 300, 1)

        # Merge: [cx, cy, w, h, confidence, class_id]
        return torch.cat([pred_boxes, scores, labels], dim=-1)  # (B, 300, 6)
class ExportRawProcessor(nn.Module):
    """Wraps LWDETR for ONNX export with raw outputs — no post-processing in the graph.

    Use this to isolate whether FP16 issues come from post-processing fusion or the main network.

    Input:
        images: (B, 3, H, W) float32

    Output:
        pred_boxes:  (B, 300, 4)   cxcywh, normalized [0,1]
        pred_logits: (B, 300, 91)  raw class logits
    """

    def __init__(self, model: nn.Module) -> None:
        super().__init__()
        self.model = model

    def forward(self, images: torch.Tensor) -> tuple[torch.Tensor, torch.Tensor]:
        outputs = self.model(images)
        if isinstance(outputs, tuple):
            return outputs[0], outputs[1]
        else:
            return outputs["pred_boxes"], outputs["pred_logits"]
```

- **step 2.** 在 `rf-detr/src/rfdetr/detr.py` 文件的 1133 行也就是 **export()** 函数后面新增如下函数：

```python
def export_for_deployment(
    self,
    output_dir: str = "output",
    shape: tuple[int, int] | None = None,
    batch_size: int = 1,
    opset_version: int = 17,
    simplify: bool = True,
    dynamic_batch: bool = False,
    patch_size: int | None = None,
) -> Path:
    """Export ONNX with embedded post-processing for TensorRT deployment.

    Produces a single ONNX file where sigmoid, argmax, and box-label merging are baked into the
    graph.  The caller only needs to resize, normalise, and run the model — the output is ready for
    threshold filtering without any additional CUDA kernels.

    Args:
        output_dir: Directory to write the exported ONNX model.
        shape: ``(height, width)`` tuple; defaults to ``(model.resolution, model.resolution)``.
        batch_size: Static batch size baked into the ONNX graph.
        opset_version: ONNX opset version to target.
        simplify: Whether to run ``onnxsim`` on the exported graph.
        patch_size: Backbone patch size. Defaults to ``model_config.patch_size``.

    Returns:
        Path to the exported ``.onnx`` file.
    """
    from copy import deepcopy

    from rfdetr.export._onnx.post_process import ExportPostProcessor
    from rfdetr.export.main import make_infer_image

    patch_size = _resolve_patch_size(patch_size, self.model_config, "export_for_deployment")
    num_windows = getattr(self.model_config, "num_windows", 1)
    if isinstance(num_windows, bool) or not isinstance(num_windows, int) or num_windows <= 0:
        raise ValueError(f"num_windows must be a positive integer, got {num_windows!r}")
    block_size = patch_size * num_windows

    if shape is None:
        shape = (self.model.resolution, self.model.resolution)
        if shape[0] % block_size != 0:
            raise ValueError(
                f"Model's default resolution ({self.model.resolution}) is not divisible by "
                f"block_size={block_size} (patch_size={patch_size} * num_windows={num_windows}). "
                f"Provide an explicit shape divisible by {block_size}.",
            )
    else:
        shape = _validate_shape_dims(shape, block_size, patch_size, num_windows)

    device = self.model.device
    self.model.model = self.model.model.to("cpu")
    model = deepcopy(self.model.model)
    model.to(device)
    try:
        os.makedirs(output_dir, exist_ok=True)

        input_tensors = make_infer_image(
            None, shape, batch_size, device, num_channels=self.model_config.num_channels
        ).to(device)

        # Wrap with post-processing so sigmoid + argmax are baked into the ONNX graph.
        # Must call model.export() first to disable anti-alias upsampling (incompatible with ONNX).
        if hasattr(model, "export"):
            model.export()
        wrapped = ExportPostProcessor(model)
        wrapped.eval()

        input_names = ["images"]
        output_names = ["output"]

        dynamic_axes = {"images": {0: "batch"}, "output": {0: "batch"}} if dynamic_batch else None

        export_kwargs = {}
        if "dynamo" in __import__("inspect").signature(torch.onnx.export).parameters:
            export_kwargs["dynamo"] = False

        output_file = os.path.join(output_dir, f"{getattr(self, 'size', 'inference_model')}.onnx")
        torch.onnx.export(
            wrapped,
            input_tensors,
            output_file,
            input_names=input_names,
            output_names=output_names,
            export_params=True,
            keep_initializers_as_inputs=False,
            do_constant_folding=True,
            verbose=False,
            opset_version=opset_version,
            dynamic_axes=dynamic_axes,
            **export_kwargs,
        )

        logger.info(f"Successfully exported ONNX model to: {output_file}")

        if simplify:
            from rfdetr.export._onnx.exporter import onnx_simplify

            onnx_simplify(output_file, input_names=["images"], input_tensors=input_tensors)

        logger.info("Export for deployment completed successfully")
        return Path(output_file)
    finally:
        self.model.model = self.model.model.to(device)
```

4. 导出 onnx 模型，在 rf-detr 新建导出文件 `export.py` 内容如下：

```python
from rfdetr import RFDETRMedium

model = RFDETRMedium(pretrain_weights="./checkpoint_best_regular.pth")

# Export with embedded post-processing (sigmoid+argmax+concat)
model.export_for_deployment(output_dir="output", shape=(576, 576))
```

```shell
cd rf-detr
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp rf-detr/output/rfdetr-medium.sim.onnx tensorRT_Pro-Vision/workspace/rfdetr-medium.onnx
cd tensorRT_Pro-Vision/workspace
bash build.sh
```

6. 执行

```shell
make rfdetr -j64
```

</details>

<details>
<summary>D-FINE支持</summary>

1. 前置条件

- **TensorRT >= 8.6**：导出使用 opset 17 的原生 `LayerNormalization`，TRT 8.6+ 才能解析。
- Python 3.11、PyTorch >= 2.0.1（本项目验证版本 2.2.2）、`onnx`、`onnxsim`。
- 以下流程在 **D-FINE-S（Objects365+COCO，640×640）** 上验证。

2. 下载 D-FINE 与权重

```shell
git clone https://github.com/Peterande/D-FINE.git
cd D-FINE
wget https://github.com/Peterande/storage/releases/download/dfinev1.0/dfine_s_obj2coco.pth
```

3. 安装环境

```shell
conda create -n dfine python=3.11.9 -y
conda activate dfine
pip install -r requirements.txt
pip install onnx onnxsim
```

> `requirements.txt` 已包含 `faster-coco-eval`、`calflops`、`loguru` 等依赖；若已有环境缺包，按该文件补齐即可。

4. 修改导出脚本 `tools/deployment/export_onnx.py`

把 `Model` 与 `torch.onnx.export` 部分改成 **单输入 + 合并输出**，并将 `opset_version` 设为 17：

```python
    class Model(nn.Module):
        def __init__(
            self,
        ) -> None:
            super().__init__()
            self.model = cfg.model.deploy()
            self.postprocessor = cfg.postprocessor.deploy()

        def forward(self, images):
            # [1, 2] 常量 + 广播：images 只连接 backbone 的第一个 Conv，
            # 避免导出 Shape/Gather/ConstantOfShape 常量生成链
            orig_target_sizes = torch.tensor(
                [[640.0, 640.0]], dtype=torch.float32, device=images.device
            )

            outputs = self.model(images)
            labels, boxes, scores = self.postprocessor(outputs, orig_target_sizes)

            # ultralytics-style 合并输出: [N, 300, 6]
            # columns: x1, y1, x2, y2, score, class
            return torch.cat(
                [boxes, scores.unsqueeze(-1), labels.to(boxes.dtype).unsqueeze(-1)],
                dim=-1,
            )

    model = Model()

    data = torch.rand(32, 3, 640, 640)
    _ = model(data)

    dynamic_axes = {"images": {0: "N"}, "output": {0: "N"}}
    output_file = args.resume.replace(".pth", ".onnx") if args.resume else "model.onnx"

    torch.onnx.export(
        model,
        (data,),
        output_file,
        input_names=["images"],
        output_names=["output"],
        dynamic_axes=dynamic_axes,
        opset_version=17,
        verbose=False,
        do_constant_folding=True,
    )
```

同时把 `--simplify` 中的 `input_shapes` 改为只包含 `images`：

```python
        input_shapes = {"images": data.shape} if dynamic else None
```

> 改动文件：导出端仅修改 `tools/deployment/export_onnx.py`；推理验证脚本 `infer.py` 为本地文件（完整代码见第 6 节，可自行保存）；`tools/inference/onnx_inf.py` 未改动。

**4.1 TensorRT 10.x 精度异常与 gather-bilinear 导出**

TensorRT 10.x 推理原始 ONNX（含 `GridSample`）时，**batch > 1 会精度退化（batch 越大越明显，batch = 1 正常），普通 FP32 也会复现**；改用 gather-bilinear 导出后结果与 ONNX Runtime 一致。COCO 全量验证：strongly-typed 下 AP 0.5073 → 0.4722，gather 恢复至 0.5051；本机 A30 FP32 batch=6 最大置信度偏差 0.54，gather 在 batch=6/16 均 ≤0.013。

TRT 8.6.x + FP32 不受影响；**TRT 10.x 且 batch > 1 时必须使用 `--gather-deform` 导出**（单图可用默认版本）。FP16 gather 在 batch=6 下与 ORT 最大置信度偏差 ≤0.033、检出框数基本一致；生产部署仍建议跑 COCO 验证。

导出时加 `--gather-deform`（默认关闭）：

```shell
python tools/deployment/export_onnx.py --check --gather-deform \
  -c configs/dfine/dfine_hgnetv2_${model}_coco.yml \
  -r dfine_s_obj2coco.pth
```

<details>
<summary>gather-bilinear 实现代码（点击展开）</summary>

在 `tools/deployment/export_onnx.py` 顶部补充（只在 `torch.onnx.is_in_onnx_export()` 分支生效，PyTorch 推理不变）：

```python
import numpy as np
import torch.nn.functional as F

_ORIGINAL_GRID_SAMPLE = F.grid_sample


def _grid_sample_bilinear_manual(value, grid):
    """Bilinear grid sample using GatherElements/Mul/Add.

    Equivalent to F.grid_sample(..., mode="bilinear", padding_mode="zeros",
    align_corners=False), but avoids ONNX GridSample, which can lose
    accuracy under TensorRT 10.x batch inference.
    """
    assert grid.dim() == 4, f"expected 4D grid, got {grid.dim()}D"
    n, c, h, w = value.shape
    hout, wout = grid.shape[1], grid.shape[2]

    # align_corners=False: [-1, 1] -> pixel coordinates
    x = ((grid[..., 0] + 1.0) * w - 1.0) * 0.5
    y = ((grid[..., 1] + 1.0) * h - 1.0) * 0.5

    x0 = torch.floor(x)
    y0 = torch.floor(y)
    x1 = x0 + 1.0
    y1 = y0 + 1.0

    wx1 = x - x0
    wx0 = 1.0 - wx1
    wy1 = y - y0
    wy0 = 1.0 - wy1

    # padding_mode="zeros": out-of-bound corners contribute zero
    x0m = ((x0 >= 0) & (x0 <= w - 1)).to(value.dtype).unsqueeze(1)
    x1m = ((x1 >= 0) & (x1 <= w - 1)).to(value.dtype).unsqueeze(1)
    y0m = ((y0 >= 0) & (y0 <= h - 1)).to(value.dtype).unsqueeze(1)
    y1m = ((y1 >= 0) & (y1 <= h - 1)).to(value.dtype).unsqueeze(1)

    x0i = x0.to(torch.long).clamp(0, w - 1)
    x1i = x1.to(torch.long).clamp(0, w - 1)
    y0i = y0.to(torch.long).clamp(0, h - 1)
    y1i = y1.to(torch.long).clamp(0, h - 1)

    value_flat = value.flatten(2)  # [N, C, H*W]

    def gather(yi, xi):
        idx = (yi * w + xi).reshape(n, 1, -1).expand(-1, c, -1)
        out = torch.gather(value_flat, 2, idx)
        return out.reshape(n, c, hout, wout)

    v00 = gather(y0i, x0i) * (x0m * y0m)
    v01 = gather(y0i, x1i) * (x1m * y0m)
    v10 = gather(y1i, x0i) * (x0m * y1m)
    v11 = gather(y1i, x1i) * (x1m * y1m)

    return (
        v00 * (wx0 * wy0).unsqueeze(1)
        + v01 * (wx1 * wy0).unsqueeze(1)
        + v10 * (wx0 * wy1).unsqueeze(1)
        + v11 * (wx1 * wy1).unsqueeze(1)
    )


def _onnx_grid_sample(
    value, grid, mode="bilinear", padding_mode="zeros", align_corners=False
):
    """Export-only GridSample replacement; eager inference keeps F.grid_sample."""
    if not torch.onnx.is_in_onnx_export():
        return _ORIGINAL_GRID_SAMPLE(
            value,
            grid,
            mode=mode,
            padding_mode=padding_mode,
            align_corners=align_corners,
        )

    assert mode == "bilinear", mode
    assert padding_mode == "zeros", padding_mode
    assert align_corners is False, align_corners
    return _grid_sample_bilinear_manual(value, grid)


def _sanitize_inf_initializers(onnx_file, fill=1e4):
    """Replace inf values in float initializers with a finite sentinel."""
    import onnx
    from onnx import numpy_helper

    model = onnx.load(onnx_file)
    changed = []
    for init in model.graph.initializer:
        if init.data_type != onnx.TensorProto.FLOAT:
            continue
        arr = numpy_helper.to_array(init)
        if np.isinf(arr).any():
            arr = np.nan_to_num(
                arr, nan=0.0, posinf=fill, neginf=-fill
            ).astype(np.float32)
            init.CopyFrom(numpy_helper.from_array(arr, init.name))
            changed.append(init.name)

    if changed:
        onnx.save(model, onnx_file)
    return changed
```

**（1）增加导出开关**：在 `argparse` 中加：

```python
    parser.add_argument(
        "--gather-deform",
        action="store_true",
        default=False,
        help="Export deformable attention with gather-bilinear (no GridSample). "
        "Use for TensorRT 10.x batch > 1 deployments or if TensorRT GridSample causes AP drift.",
    )
```

**（2）把 `torch.onnx.export(...)` 改成**：

```python
    if args.gather_deform:
        F.grid_sample = _onnx_grid_sample
    try:
        torch.onnx.export(
            model,
            (data,),
            output_file,
            input_names=["images"],
            output_names=["output"],
            dynamic_axes=dynamic_axes,
            opset_version=17,
            verbose=False,
            do_constant_folding=True,
        )
    finally:
        if args.gather_deform:
            F.grid_sample = _ORIGINAL_GRID_SAMPLE

    if args.gather_deform:
        replaced = _sanitize_inf_initializers(output_file, fill=1e4)
        if replaced:
            print(f"Replaced inf initializers: {replaced}")
```
</details>

导出后检查：默认模式有 9 个 `GridSample`；`--gather-deform` 模式 `GridSample` 为 0；两种模式输出接口均为 `images [N,3,640,640]` → `output [N,300,6]`。

5. 导出 ONNX

```shell
export model=s
python tools/deployment/export_onnx.py --check \
  -c configs/dfine/dfine_hgnetv2_${model}_coco.yml \
  -r dfine_s_obj2coco.pth
```

TensorRT 10.x 且需要批量推理（batch > 1）时，使用 `--gather-deform` 重新导出（见 4.1；单图 batch=1 可用默认导出，FP16 部署请先验证）。

> 权重官方对应配置为 `configs/dfine/objects365/dfine_hgnetv2_s_obj2coco.yml`；上面沿用已验证命令使用 `dfine_hgnetv2_s_coco.yml`，两者模型结构一致（仅数据集/训练超参不同），不影响导出。

输出 `dfine_s_obj2coco.onnx`：

| 名称 | 类型 | 形状 | 说明 |
|---|---|---|---|
| `images` | float32 | `[N, 3, 640, 640]` | RGB、`/255`、拉伸 resize；无 letterbox、无 mean/std |
| `output` | float32 | `[N, 300, 6]` | `x1, y1, x2, y2, score, class` |

- 坐标为 640×640 输入图坐标系，按 score 降序；
- 无 NMS、无图内阈值过滤；
- 默认：opset 17，约 890 个节点，9 个 `GridSample`；
- `--gather-deform`：约 1763 个节点，0 个 `GridSample`；
- 两种模式 I/O 相同：`images [N,3,640,640]` → `output [N,300,6]`，动态 batch 正常。

6. Python 推理验证

完整脚本如下（仅依赖 `opencv-python`、`numpy`、`onnxruntime`）：

```shell
python infer.py --onnx dfine_s_obj2coco.onnx --input car.jpg --conf 0.25
```

```python
"""
D-FINE ONNX 推理最小示例（仅供梳理前后处理，可直接对照 C++ 实现）.

模型 I/O:
    images : float32 [1, 3, 640, 640]  RGB /255, 拉伸 resize 到 640x640
    output : float32 [1, 300, 6]       每行 x1, y1, x2, y2, score, class
                                       坐标为 640x640 图像素坐标, 按 score 降序

预处理 (步骤与官方 val_dataloader 一致, resize 使用 OpenCV):
    1. cv2.imread 读入 BGR
    2. cv2.resize 拉伸到 640x640 (无 letterbox / 无 padding)
    3. BGR -> RGB, float32 /255, HWC -> CHW, 增加 batch 维
    注意: 没有 mean-std 归一化。resize 用 OpenCV INTER_LINEAR,
         与官方 PIL BILINEAR 存在像素级差异 (下采样核不同), 便于 C++ 对齐。

后处理:
    1. 按 score 过滤 (D-FINE 已按分数排序, 无 NMS)
    2. 框从 640 坐标系按 (W/640, H/640) 缩放到原图
    3. 裁剪到图像边界
"""

import argparse

import cv2
import numpy as np
import onnxruntime as ort

COCO_NAMES = [
    "person", "bicycle", "car", "motorcycle", "airplane", "bus", "train", "truck",
    "boat", "traffic light", "fire hydrant", "stop sign", "parking meter", "bench",
    "bird", "cat", "dog", "horse", "sheep", "cow", "elephant", "bear", "zebra",
    "giraffe", "backpack", "umbrella", "handbag", "tie", "suitcase", "frisbee",
    "skis", "snowboard", "sports ball", "kite", "baseball bat", "baseball glove",
    "skateboard", "surfboard", "tennis racket", "bottle", "wine glass", "cup",
    "fork", "knife", "spoon", "bowl", "banana", "apple", "sandwich", "orange",
    "broccoli", "carrot", "hot dog", "pizza", "donut", "cake", "chair", "couch",
    "potted plant", "bed", "dining table", "toilet", "tv", "laptop", "mouse",
    "remote", "keyboard", "cell phone", "microwave", "oven", "toaster", "sink",
    "refrigerator", "book", "clock", "vase", "scissors", "teddy bear", "hair drier",
    "toothbrush",
]


def preprocess(image, size=640):
    """BGR image -> float32 [1, 3, size, size]，拉伸 resize.

    步骤与官方 val_dataloader 一致；resize 使用 OpenCV INTER_LINEAR，
    与官方 PIL BILINEAR 存在像素级差异（下采样核不同），便于 C++ 对齐。
    """
    resized = cv2.resize(image, (size, size), interpolation=cv2.INTER_LINEAR)
    rgb = cv2.cvtColor(resized, cv2.COLOR_BGR2RGB).astype(np.float32) / 255.0
    chw = rgb.transpose(2, 0, 1)[None]  # HWC -> CHW, add batch
    return chw


def postprocess(pred, image_shape, conf_thres=0.25):
    """[1, 300, 6] -> [N, 6]，框从 640 坐标系映射回原图."""
    height, width = image_shape[:2]
    scale_x, scale_y = width / 640.0, height / 640.0

    results = []
    for x1, y1, x2, y2, score, label in pred[0]:
        if score < conf_thres:
            continue
        x1 = float(np.clip(x1 * scale_x, 0, width))
        x2 = float(np.clip(x2 * scale_x, 0, width))
        y1 = float(np.clip(y1 * scale_y, 0, height))
        y2 = float(np.clip(y2 * scale_y, 0, height))
        results.append([x1, y1, x2, y2, float(score), int(label)])

    return np.array(results, dtype=np.float32).reshape(-1, 6)


def hsv2bgr(h, s, v):
    h_i = int(h * 6)
    f = h * 6 - h_i
    p = v * (1 - s)
    q = v * (1 - f * s)
    t = v * (1 - (1 - f) * s)

    r, g, b = 0, 0, 0
    if h_i == 0:
        r, g, b = v, t, p
    elif h_i == 1:
        r, g, b = q, v, p
    elif h_i == 2:
        r, g, b = p, v, t
    elif h_i == 3:
        r, g, b = p, q, v
    elif h_i == 4:
        r, g, b = t, p, v
    elif h_i == 5:
        r, g, b = v, p, q

    return int(b * 255), int(g * 255), int(r * 255)


def random_color(label):
    h_plane = (((label << 2) ^ 0x937151) % 100) / 100.0
    s_plane = (((label << 3) ^ 0x315793) % 100) / 100.0
    return hsv2bgr(h_plane, s_plane, 1)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--onnx", type=str, default="dfine_s_obj2coco.onnx")
    parser.add_argument("--input", type=str, default="car.jpg")
    parser.add_argument("--conf", type=float, default=0.25)
    parser.add_argument("--output", type=str, default="infer.jpg")
    args = parser.parse_args()

    image = cv2.imread(args.input)
    assert image is not None, f"cannot read {args.input}"

    session = ort.InferenceSession(args.onnx, providers=["CPUExecutionProvider"])
    pred = session.run(None, {"images": preprocess(image)})[0]

    boxes = postprocess(pred, image.shape, args.conf)

    for obj in boxes:
        left, top, right, bottom = int(obj[0]), int(obj[1]), int(obj[2]), int(obj[3])
        confidence, label = float(obj[4]), int(obj[5])
        color = random_color(label)

        cv2.rectangle(image, (left, top), (right, bottom), color, 2, cv2.LINE_AA)

        caption = f"{COCO_NAMES[label]} {confidence:.2f}"
        w, _ = cv2.getTextSize(caption, 0, 1, 2)[0]
        cv2.rectangle(image, (left - 3, top - 33), (left + w + 10, top), color, -1)
        cv2.putText(image, caption, (left, top - 5), 0, 1, (0, 0, 0), 2, 16)

    cv2.imwrite(args.output, image)
    print(f"{len(boxes)} detections saved to {args.output}")


if __name__ == "__main__":
    main()
```

> 预处理：`cv2.imread` → 拉伸 resize 640×640 → RGB → `/255` → CHW → batch；无 letterbox、无 mean/std。
>
> 后处理：按 score 过滤 → `x *= W/640`、`y *= H/640` → 裁剪到图像边界；D-FINE 无 NMS。
>
> `np.clip` 用于把 DETR 回归框约束到图像范围（框可能越界；ultralytics 的 `scale_boxes` 内部也做同样裁剪）。`float()` 只是把 numpy 标量转为 Python float，非必需。
>
> 官方 PyTorch 验证流程使用 PIL 的 BILINEAR resize；这里使用 `cv2.resize` 便于与 C++ OpenCV 对齐，两者像素级略有差异（`car.jpg` 最大差 0.302），不影响主要检测。若需完全对齐官方精度，可改用 `PIL.Image.resize((640, 640), Image.BILINEAR)`。

7. engine 生成

```shell
cp dfine_s_obj2coco.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 在 build.sh 中追加（动态 batch；TRT >= 8.6）
${TRTEXEC} --onnx=dfine_s_obj2coco.onnx \
  --minShapes=images:1x3x640x640 \
  --optShapes=images:1x3x640x640 \
  --maxShapes=images:16x3x640x640 \
  --saveEngine=dfine_s_obj2coco.FP32.trtmodel
```

- **TRT 8.6.x**：默认 GridSample 版本不需要重建 engine（ONNX sha256 与之前一致），本机 RTX 4060 FP32 约 5.44–5.47 ms/图。
- **TRT 10.x**：batch > 1 时必须使用 `--gather-deform` 版本，删除/重命名旧 engine 后重新构建，本机 FP32 gather engine 约 5.71 ms/图；batch = 1 单图推理可用默认版本。
- 默认推荐 FP32；FP16 部署请先跑一次 COCO 验证。
- 引擎输出 `output: [1, 300, 6]`，无需 NMS。

8. 执行

```shell
make dfine -j64
```

首次运行会自动由 `dfine_s_obj2coco.onnx` 构建 `workspace/dfine_s_obj2coco.FP32.trtmodel`（max batch 16），推理结果保存到 `workspace/dfine_s_obj2coco_D-FINE_FP32_result/`。默认 FP32；如需 FP16，可取消 `src/application/app_dfine.cpp` 中 `TRT::Mode::FP16` 的注释（需删除旧引擎重新生成），并按 4.1 验证精度。TRT 10.x 批量推理请按 4.1 使用 `--gather-deform` 导出的 ONNX（文件仍命名为 `dfine_s_obj2coco.onnx`）。

**实现说明**：C++ 推理任务位于 `src/application/app_dfine`：
- 预处理同 `app_rtdetr`：拉伸 resize 640×640、RGB、`/255`，无 letterbox、无 mean/std；
- 后处理参照 YOLOv10 的 NMS-free decode kernel：`output` 为 `[N, 300, 6]`，按 score 过滤后直接读框，无 NMS；
- 框映射：kernel 内 `x *= W/640`、`y *= H/640` 并裁剪到原图边界；
- **两种 ONNX 的 C++ decode 完全相同**：I/O 均为 `images [N,3,640,640]` → `output [N,300,6]`；切换 `--gather-deform` 只需替换 ONNX 并重建 engine。

9. 验证

- 远程 COCO2017val 全量 5000 张（FP32）：TRT 8.6.1 默认 GridSample AP **0.5073**（与 PyTorch 持平）；TRT 10.16.1 strongly-typed 原始 ONNX **0.4722**，改用 `--gather-deform` 后 **0.5051**；
- 本地 RTX 4060 FP32：默认约 5.44–5.47 ms/图，gather 约 5.71 ms/图；
- 本地 A30 / TRT 10.16.1 批量推理（6 图，对比 ONNX Runtime）：原始 GridSample ONNX 最大置信度偏差 0.54、`zgjr` 检出框 17 → 5；gather ONNX 在 batch=6/16 下最大偏差 ≤0.013，检出框数与 ORT 一致；gather FP16（batch=6）最大偏差 ≤0.033，约 1.86 ms/图；默认 engine 在 `car.jpg` 上输出 10 框。

</details>

<a id="docs-h2detr" name="docs-h2detr"></a>

<details>
<summary>H2-DETR支持</summary>

1. 前置条件

- **TensorRT >= 8.6**；统一使用 opset 17：TensorRT 8.6 无法正确解析 opset 18 的 `ReduceMax/ReduceMean`（`axes` 作为输入），TRT 10.16 已验证 opset 17/18 均可正常构建。
- **TensorRT 10.x 部署必须使用 `--gather-deform` 导出**（gather-bilinear 替代原生 `GridSample`），否则 COCO AP 会掉 3.6~11.7 个点，详见第 10 节；TensorRT 8.6 使用该版本同样正常。
- Python 3.11、PyTorch >= 2.6.0、`onnx`、`onnxsim`、`onnxruntime`。
- 以下流程在 **H2-DETR-S（COCO，640×640）** 上验证。

2. 下载与安装

```shell
git clone https://github.com/Intellindust-AI-Lab/H2-DETR.git
cd H2-DETR
wget https://github.com/capsule2077/H2-DETR/releases/download/v1/h2detr_s.pth

conda create -n h2detr python=3.11 -y
conda activate h2detr
pip install torch==2.6.0 torchvision==0.21.0
pip install -r requirements.txt
pip install onnx onnxruntime onnxsim sympy
```

3. 导出 ONNX

```shell
# 统一使用 opset 17（TRT 8.6 / 10.16 均验证）
# TRT 10.x 必须加 --gather-deform：用 GatherElements 等价替换 GridSample
python tools/deployment/export_onnx.py \
  -c configs/h2detr/h2detr_s.yml \
  -r h2detr_s.pth \
  --opset 17 --no-orig-size --merge-output --gather-deform \
  --check --simplify \
  -o h2detr_s.dynamic.merged.gather.onnx
```

- 本仓库 C++ 示例使用动态 batch：不加 `--static`，并先应用下方 engine 补丁；静态 batch 仅适合单图/其它部署（加 `--static -o h2detr_s.static.merged.gather.onnx`）；
- `--no-orig-size --merge-output` 将输出合并为 `[N,300,6]`；
- `--gather-deform`：导出的 ONNX 不含 `GridSample`（用 GatherElements 实现等价的 bilinear 采样），TensorRT 10.x 下 AP 与 ONNX Runtime 持平；不加该参数的版本在 TensorRT 10.x 会掉点，详见第 10 节。

<details>
<summary>导出脚本（点击展开）</summary>

```python
"""
H2-DETR: Hierarchical Hybrid Vision Transformer for Real-Time Object Detection
Copyright (c) 2026 The H2-DETR Authors. All Rights Reserved.
---------------------------------------------------------------------------------
Modified from Edgecrafter (https://github.com/Intellindust-AI-Lab/EdgeCrafter)
---------------------------------------------------------------------------------
D-FINE: Redefine Regression Task of DETRs as Fine-grained Distribution Refinement
Copyright (c) 2024 The D-FINE Authors. All Rights Reserved.
---------------------------------------------------------------------------------
Modified from RT-DETR (https://github.com/lyuwenyu/RT-DETR)
Copyright (c) 2023 lyuwenyu. All Rights Reserved.
"""

import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..'))

import numpy as np
import torch
import torch.nn as nn
import torch.nn.functional as F

from engine.core import YAMLConfig


_ORIGINAL_GRID_SAMPLE = F.grid_sample


def _grid_sample_bilinear_manual(value, grid):
    """Bilinear grid sample with GatherElements instead of ONNX GridSample.

    Equivalent to F.grid_sample(value, grid, mode='bilinear',
    padding_mode='zeros', align_corners=False). TensorRT 10.x's native
    GridSample path loses accuracy (especially with batch > 1); this
    gather-based form avoids it. The batch dim of value/grid may be
    dynamic, so reshapes only use -1.
    """
    assert grid.dim() == 4, f'expected 4D grid, got {grid.dim()}D'
    n, c, h, w = value.shape
    hout, wout = grid.shape[1], grid.shape[2]

    # align_corners=False: [-1, 1] -> pixel coordinates
    x = ((grid[..., 0] + 1.0) * w - 1.0) * 0.5
    y = ((grid[..., 1] + 1.0) * h - 1.0) * 0.5

    x0 = torch.floor(x)
    y0 = torch.floor(y)
    x1 = x0 + 1.0
    y1 = y0 + 1.0

    wx1 = x - x0
    wx0 = 1.0 - wx1
    wy1 = y - y0
    wy0 = 1.0 - wy1

    # padding_mode='zeros': out-of-bound corners contribute zero
    x0m = ((x0 >= 0) & (x0 <= w - 1)).to(value.dtype).unsqueeze(1)
    x1m = ((x1 >= 0) & (x1 <= w - 1)).to(value.dtype).unsqueeze(1)
    y0m = ((y0 >= 0) & (y0 <= h - 1)).to(value.dtype).unsqueeze(1)
    y1m = ((y1 >= 0) & (y1 <= h - 1)).to(value.dtype).unsqueeze(1)

    x0i = x0.to(torch.long).clamp(0, w - 1)
    x1i = x1.to(torch.long).clamp(0, w - 1)
    y0i = y0.to(torch.long).clamp(0, h - 1)
    y1i = y1.to(torch.long).clamp(0, h - 1)

    # [N, C, H, W] -> [N, C, H*W]; broadcast the index over channels
    value_flat = value.reshape(-1, c, h * w)
    zero = torch.zeros(c, dtype=torch.long, device=value.device).reshape(1, c, 1)

    def gather(yi, xi):
        idx = (yi * w + xi).reshape(-1, 1, hout * wout) + zero
        out = torch.gather(value_flat, 2, idx)
        return out.reshape(-1, c, hout, wout)

    v00 = gather(y0i, x0i) * (x0m * y0m)
    v01 = gather(y0i, x1i) * (x1m * y0m)
    v10 = gather(y1i, x0i) * (x0m * y1m)
    v11 = gather(y1i, x1i) * (x1m * y1m)

    return (
        v00 * (wx0 * wy0).unsqueeze(1)
        + v01 * (wx1 * wy0).unsqueeze(1)
        + v10 * (wx0 * wy1).unsqueeze(1)
        + v11 * (wx1 * wy1).unsqueeze(1)
    )


def _onnx_grid_sample(
    value, grid, mode='bilinear', padding_mode='zeros', align_corners=False
):
    """Export-only GridSample replacement; eager inference keeps F.grid_sample."""
    if not torch.onnx.is_in_onnx_export():
        return _ORIGINAL_GRID_SAMPLE(
            value,
            grid,
            mode=mode,
            padding_mode=padding_mode,
            align_corners=align_corners,
        )

    assert mode == 'bilinear', mode
    assert padding_mode == 'zeros', padding_mode
    assert align_corners is False, align_corners
    return _grid_sample_bilinear_manual(value, grid)


def _sanitize_inf_initializers(onnx_file, fill=1e4):
    """Replace inf values in float initializers with a finite sentinel."""
    import onnx
    from onnx import numpy_helper

    model = onnx.load(onnx_file)
    changed = []
    for init in model.graph.initializer:
        if init.data_type != onnx.TensorProto.FLOAT:
            continue
        arr = numpy_helper.to_array(init)
        if np.isinf(arr).any():
            arr = np.nan_to_num(
                arr, nan=0.0, posinf=fill, neginf=-fill
            ).astype(np.float32)
            init.CopyFrom(numpy_helper.from_array(arr, init.name))
            changed.append(init.name)

    if changed:
        onnx.save(model, onnx_file)
    return changed


def _count_grid_sample(onnx_model):
    return sum(1 for node in onnx_model.graph.node if node.op_type == 'GridSample')


def main(args, ):
    """main
    """
    cfg = YAMLConfig(args.config, resume=args.resume)

    task = cfg.yaml_cfg['task']

    if args.resume:
        cfg.yaml_cfg['HierarchicalHybridViTAdapter']['skip_load_backbone'] = True
        checkpoint = torch.load(args.resume, map_location='cpu')
        if 'ema' in checkpoint:
            state = checkpoint['ema']['module']
        else:
            state = checkpoint['model']

        # NOTE load train mode state -> convert to deploy mode
        cfg.model.load_state_dict(state)

    else:
        # raise AttributeError('Only support resume to load model.state_dict by now.')
        print('not load model.state_dict, use default init state dict...')

    img_size = cfg.yaml_cfg["eval_spatial_size"]
    if args.merge_output and task != 'detection':
        raise ValueError('--merge-output is only supported for detection models')

    class Model(nn.Module):
        def __init__(self, ) -> None:
            super().__init__()
            self.model = cfg.model.deploy()
            self.postprocessor = cfg.postprocessor.deploy()
            self.input_size = torch.tensor(
                [[img_size[1], img_size[0]]], dtype=torch.int64
            )

        def forward(self, images, orig_target_sizes=None):
            if orig_target_sizes is None:
                # Boxes stay in the 640x640 input coordinate system;
                # scaling to the original image size is done outside.
                orig_target_sizes = self.input_size.to(images.device)
            outputs = self.model(images)
            outputs = self.postprocessor(outputs, orig_target_sizes)
            if args.merge_output:
                labels, boxes, scores = outputs
                outputs = torch.cat(
                    [boxes, scores.unsqueeze(-1), labels.to(boxes.dtype).unsqueeze(-1)],
                    dim=-1,
                )
            return outputs

    model = Model()

    data = torch.rand(1, 3, *img_size)
    if args.no_orig_size:
        inputs = (data, )
        input_names = ['images']
    else:
        size = torch.tensor([img_size])
        inputs = (data, size)
        input_names = ['images', 'orig_target_sizes']
    _ = model(*inputs)

    if args.static:
        dynamic_axes = None
    else:
        dynamic_axes = {'images': {0: 'N'}}
        if not args.no_orig_size:
            dynamic_axes['orig_target_sizes'] = {0: 'N'}
        if args.merge_output:
            dynamic_axes['output'] = {0: 'N'}

    output_file = args.output or (args.resume.replace('.pth', '.onnx') if args.resume else 'model.onnx')
    if args.merge_output:
        output_names = ['output']
    else:
        output_names = ['labels', 'boxes', 'scores'] + (['masks'] if task == 'segmentation' else [])

    # Optional TensorRT 10.x workaround: replace GridSample with an
    # equivalent gather-bilinear implementation. Eager PyTorch inference is
    # unchanged, and the default export keeps the original GridSample graph.
    if args.gather_deform:
        F.grid_sample = _onnx_grid_sample
    try:
        torch.onnx.export(
            model,
            inputs,
            output_file,
            input_names=input_names,
            output_names=output_names,
            dynamic_axes=dynamic_axes,
            opset_version=args.opset,
            verbose=False,
            do_constant_folding=True,
        )
    finally:
        if args.gather_deform:
            F.grid_sample = _ORIGINAL_GRID_SAMPLE

    if args.gather_deform:
        replaced = _sanitize_inf_initializers(output_file, fill=1e4)
        if replaced:
            print(f'Replaced inf initializers: {replaced}')

    if args.check:
        import onnx
        onnx_model = onnx.load(output_file)
        onnx.checker.check_model(onnx_model)
        n_grid = _count_grid_sample(onnx_model)
        print(f'Check export onnx model done... GridSample nodes: {n_grid}')
        if args.gather_deform:
            assert n_grid == 0, 'GridSample was not fully replaced'

    if args.simplify:
        import onnx
        import onnxsim
        input_shapes = {
            name: list(tensor.shape) for name, tensor in zip(input_names, inputs)
        }
        onnx_model_simplify, check = onnxsim.simplify(output_file, test_input_shapes=input_shapes)
        onnx.save(onnx_model_simplify, output_file)
        n_grid = _count_grid_sample(onnx_model_simplify)
        print(f'Simplify onnx model {check}... GridSample nodes: {n_grid}')
        if args.gather_deform:
            assert n_grid == 0, 'GridSample was not fully replaced'


if __name__ == '__main__':

    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument('--config', '-c', default='configs/h2detr/h2detr_m.yml', type=str, )
    parser.add_argument('--resume', '-r', type=str, )
    parser.add_argument('--opset', type=int, default=17,)
    parser.add_argument('--check',  action='store_true')
    parser.add_argument('--simplify',  action='store_true')
    parser.add_argument('--static', action='store_true',
                        help='Export with static batch size 1 (no dynamic axes).')
    parser.add_argument('--no-orig-size', action='store_true',
                        help='Drop the orig_target_sizes input and keep boxes in '
                             'the 640x640 input coordinate system.')
    parser.add_argument('--merge-output', action='store_true',
                        help='Merge labels/boxes/scores into a single output '
                             '[N,300,6] (x1,y1,x2,y2,score,class).')
    parser.add_argument('--output', '-o', type=str, default=None,
                        help='Output ONNX path (default: <resume>.onnx).')
    parser.add_argument('--gather-deform', action='store_true',
                        help='Export deformable attention with gather-bilinear '
                             '(no GridSample). Use for TensorRT 10.x deployments '
                             'or if native GridSample causes AP drift.')
    args = parser.parse_args()
    main(args)
```

</details>

<details>
<summary>动态 batch 补丁（点击展开）</summary>

```diff
diff --git a/engine/h2detr/backbone.py b/engine/h2detr/backbone.py
index 3b4011e..4ee62bc 100644
--- a/engine/h2detr/backbone.py
+++ b/engine/h2detr/backbone.py
@@ -343,7 +343,9 @@ class Attention(nn.Module):
     def forward(self, x, rope_sincos=None):
-        B, N, C = x.shape
+        # Keep batch as -1, but freeze the static seq/channel dims with int()
+        # so ONNX export does not need Shape/Gather machinery for them.
+        N, C = int(x.shape[1]), int(x.shape[2])
         # qkv = self.qkv(x).reshape(B, N, 3, self.num_heads, C // self.num_heads).permute(2, 0, 3, 1, 4)
         # q, k, v = qkv.unbind(0)
-
-        qkv = self.qkv(x).reshape(B, N, 3, self.num_heads, C // self.num_heads) # .permute(2, 0, 3, 1, 4)
+
+        qkv = self.qkv(x).reshape(-1, N, 3, self.num_heads, C // self.num_heads) # .permute(2, 0, 3, 1, 4)
         # q, k, v = qkv.unbind(2)
@@ -363,6 +365,6 @@ class Attention(nn.Module):

-        x = torch.nn.functional.scaled_dot_product_attention(q, k, v,
+        x = torch.nn.functional.scaled_dot_product_attention(q, k, v,
                                                              dropout_p=self.attn_drop if self.training else 0.0,
                                                              )
-        x = x.transpose(1, 2).reshape([B, N, C])
+        x = x.transpose(1, 2).reshape(-1, N, C)
         x = self.proj(x)
@@ -491,5 +493,5 @@ class HierarchicalHybridVisionTransformer(nn.Module):
     ) -> torch.Tensor:
-        b, c, h, w = x.shape
-        x_tokens = x.flatten(2).transpose(1, 2)
-        register_token = stage_token.expand(b, -1, -1)
+        c, h, w = int(x.shape[1]), int(x.shape[2]), int(x.shape[3])
+        x_tokens = x.reshape(-1, c, h * w).transpose(1, 2)
+        register_token = stage_token.expand(x_tokens.shape[0], -1, -1)
         x_tokens = torch.cat((register_token, x_tokens), dim=1)
@@ -501,3 +503,3 @@ class HierarchicalHybridVisionTransformer(nn.Module):
         x_tokens = x_tokens[:, 1:]
-        return x_tokens.transpose(1, 2).reshape(b, c, h, w).contiguous()
+        return x_tokens.transpose(1, 2).reshape(-1, c, h, w).contiguous()

diff --git a/engine/h2detr/decoder.py b/engine/h2detr/decoder.py
index 16e5b79..cf68a9b 100644
--- a/engine/h2detr/decoder.py
+++ b/engine/h2detr/decoder.py
@@ -82,6 +82,6 @@ class Integral(nn.Module):
     def forward(self, x, project):
-        shape = x.shape
+        L = int(x.shape[1])
         x = F.softmax(x.reshape(-1, self.reg_max + 1), dim=1)
         x = F.linear(x, project.to(x.device)).reshape(-1, 4)
-        return x.reshape(list(shape[:-1]) + [-1])
+        return x.reshape(-1, L, 4)

@@ -98,7 +98,7 @@ class LQE(nn.Module):
     def forward(self, scores, pred_corners):
-        B, L, _ = pred_corners.size()
-        prob = F.softmax(pred_corners.reshape(B, L, 4, self.reg_max+1), dim=-1)
+        L = int(pred_corners.size(1))
+        prob = F.softmax(pred_corners.reshape(-1, L, 4, self.reg_max+1), dim=-1)
         prob_topk, _ = prob.topk(self.k, dim=-1)
         stat = torch.cat([prob_topk, prob_topk.mean(dim=-1, keepdim=True)], dim=-1)
-        quality_score = self.reg_conf(stat.reshape(B, L, -1))
+        quality_score = self.reg_conf(stat.reshape(-1, L, 4 * (self.k + 1)))
         return scores + quality_score
@@ -183,8 +183,8 @@ class MSDeformableAttention(nn.Module):
         """
-        bs, Len_q = query.shape[:2]
+        Len_q = int(query.shape[1])

         sampling_offsets: torch.Tensor = self.sampling_offsets(query)
-        sampling_offsets = sampling_offsets.reshape(bs, Len_q, self.num_heads, sum(self.num_points_list), 2)
+        sampling_offsets = sampling_offsets.reshape(-1, Len_q, self.num_heads, sum(self.num_points_list), 2)

-        attention_weights = self.attention_weights(query).reshape(bs, Len_q, self.num_heads, sum(self.num_points_list))
+        attention_weights = self.attention_weights(query).reshape(-1, Len_q, self.num_heads, sum(self.num_points_list))
         attention_weights = F.softmax(attention_weights, dim=-1)
@@ -194,3 +194,3 @@ class MSDeformableAttention(nn.Module):
             offset_normalizer = offset_normalizer.flip([1]).reshape(1, 1, 1, self.num_levels, 1, 2)
-            sampling_locations = reference_points.reshape(bs, Len_q, 1, self.num_levels, 1, 2) + sampling_offsets / offset_normalizer
+            sampling_locations = reference_points.reshape(-1, Len_q, 1, self.num_levels, 1, 2) + sampling_offsets / offset_normalizer
         elif reference_points.shape[-1] == 4:
@@ -317,3 +317,5 @@ class TransformerDecoder(nn.Module):
             value = value * memory_mask.to(value.dtype).unsqueeze(-1)
-        value = value.reshape(value.shape[0], value.shape[1], self.num_head, -1)
+        value = value.reshape(
+            -1, int(value.shape[1]), self.num_head, int(value.shape[-1]) // self.num_head
+        )
         split_shape = [h * w for h, w in memory_spatial_shapes]
@@ -611,5 +613,7 @@ class H2DETRTransformer(nn.Module):
         for i, feat in enumerate(proj_feats):
-            _, _, h, w = feat.shape
-            # [b, c, h, w] -> [b, h*w, c]
-            feat_flatten.append(feat.flatten(2).permute(0, 2, 1))
+            _, c, h, w = feat.shape
+            # [b, c, h, w] -> [b, h*w, c] without dynamic Shape for flatten()
+            feat_flatten.append(
+                feat.reshape(-1, int(c), int(h) * int(w)).permute(0, 2, 1)
+            )
             # [num_levels, 2]
@@ -661,4 +665,2 @@ class H2DETRTransformer(nn.Module):
             valid_mask = self.valid_mask
-        if memory.shape[0] > 1:
-            anchors = anchors.repeat(memory.shape[0], 1, 1)

@@ -707,4 +709,12 @@ class H2DETRTransformer(nn.Module):

-        topk_anchors = outputs_anchors_unact.gather(dim=1, \
-            index=topk_ind.unsqueeze(-1).repeat(1, 1, outputs_anchors_unact.shape[-1]))
+        if outputs_anchors_unact.shape[0] == 1:
+            # Anchors are shared across the batch. index_select avoids
+            # expanding them to [N, L, 4] and keeps the batch dim dynamic.
+            anchors_2d = outputs_anchors_unact.reshape(-1, outputs_anchors_unact.shape[-1])
+            topk_anchors = anchors_2d.index_select(
+                0, topk_ind.reshape(-1)
+            ).reshape(-1, topk, anchors_2d.shape[-1])
+        else:
+            topk_anchors = outputs_anchors_unact.gather(dim=1, \
+                index=topk_ind.unsqueeze(-1).repeat(1, 1, outputs_anchors_unact.shape[-1]))

diff --git a/engine/h2detr/utils.py b/engine/h2detr/utils.py
index 6daff6a..d9be6aa 100644
--- a/engine/h2detr/utils.py
+++ b/engine/h2detr/utils.py
@@ -117,3 +117,3 @@ def deformable_attention_core_func_v2(\
     for level, (h, w) in enumerate(value_spatial_shapes):
-        value_l = value[level].reshape(bs * n_head, c, h, w)
+        value_l = value[level].reshape(-1, c, h, w)
         sampling_grid_l: torch.Tensor = sampling_locations_list[level]
@@ -143,5 +143,5 @@ def deformable_attention_core_func_v2(\

-    attn_weights = attention_weights.permute(0, 2, 1, 3).reshape(bs * n_head, 1, Len_q, sum(num_points_list))
+    attn_weights = attention_weights.permute(0, 2, 1, 3).reshape(-1, 1, Len_q, sum(num_points_list))
     weighted_sample_locs = torch.concat(sampling_value_list, dim=-1) * attn_weights
-    output = weighted_sample_locs.sum(-1).reshape(bs, n_head * c, Len_q)
+    output = weighted_sample_locs.sum(-1).reshape(-1, n_head * c, Len_q)
```

</details>

4. 模型 I/O

| 名称 | 类型 | 形状 | 说明 |
|---|---|---|---|
| `images` | float32 | `[N, 3, 640, 640]` | RGB、`/255`、ImageNet mean/std，拉伸 resize |
| `output` | float32 | `[N, 300, 6]` | `x1, y1, x2, y2, score, class` |

- 坐标为 640×640 输入图坐标系；ONNX 内已完成 sigmoid + top-300，按 score 降序；
- 无 NMS、无图内阈值过滤；class 为 0–79。

5. 执行

```shell
cp h2detr_s.dynamic.merged.gather.onnx tensorRT_Pro-Vision/workspace/h2detr_s.onnx
cd tensorRT_Pro-Vision
make h2detr -j64
```

首次运行会自动由 `h2detr_s.onnx` 构建 `workspace/h2detr_s.FP32.trtmodel`（max batch 16，2GB workspace），结果保存到 `workspace/h2detr_s_H2-DETR_FP32_result/`。默认 FP32；如需 FP16，可取消 `src/application/app_h2detr.cpp` 中 `TRT::Mode::FP16` 的注释（需删除旧引擎重新生成）。

> 替换 ONNX 后请删除旧 engine，确保重新构建。

6. 前后处理

- 预处理：拉伸 resize 640×640（无 letterbox）→ RGB → `/255` → ImageNet mean/std（`[0.485,0.456,0.406]` / `[0.229,0.224,0.225]`）→ CHW；
- 后处理：`score >= conf`（默认 0.4）→ `x *= W/640`、`y *= H/640` → clip 到图像边界 → 丢弃 `x2<=x1` 或 `y2<=y1` 的框；无 NMS。

7. 实现说明

C++ 推理任务位于 `src/application/app_h2detr`：
- 预处理同 D-FINE（拉伸 resize），归一化改为 ImageNet mean/std；
- 后处理参照 D-FINE 的 NMS-free decode kernel，增加非法框过滤；
- 默认 FP32、max batch 16；H2-DETR backbone 构建需要 >1GB workspace，入口使用 2GB。

8. 验证

- `car.jpg`（conf 0.4）：6 个框（4 person、1 bus、1 tie），与 Python 参考一致；
- 动态 batch 1/6 正常；
- 同一 `--gather-deform` opset 17 ONNX 在 TensorRT 8.6.1（本机 RTX 4060）和 TensorRT 10.16.1（A30）上均构建通过；
- `--gather-deform` 版本（0 个 `GridSample`）在 TensorRT 10.16.1 上 COCO AP 0.5312，与 ONNX Runtime 持平，见第 10 节；
- 本机 RTX 4060 FP32（原 ONNX，含 GridSample）：约 9.8 ms/图。

9. H2-DETR-S vs YOLO26s 延迟对比（A30 / TRT 10.16.1）

测试条件：batch=1、640×640、静态 engine、GPU 空闲、`trtexec --warmUp=500 --iterations=1000 --avgRuns=100`；H2-DETR-S 使用**原 ONNX（含 `GridSample`）**，两个模型的构建参数和测速方式完全相同。表中 engine = GPU Compute Time，e2e = trtexec Latency。

| 精度 | H2-DETR-S engine / e2e | YOLO26s engine / e2e | H2 比 YOLO 多 | H2 / YOLO |
|---|---:|---:|---:|---:|
| **FP16** | **2.73 / 3.20 ms** | **1.69 / 2.12 ms** | **+1.04 / +1.08 ms** | **1.62x / 1.51x** |
| FP32 + TF32 | 5.62 / 6.11 ms | 2.61 / 3.03 ms | +3.01 / +3.08 ms | 2.16x / 2.02x |
| FP32 + noTF32 | 9.21 / 9.67 ms | 4.37 / 4.80 ms | +4.84 / +4.87 ms | 2.11x / 2.02x |

- FP16 下 H2-DETR-S 比 YOLO26s 慢约 1.0 ms（engine），与官方 teaser 的 1~2 ms 差距一致；
- H2-DETR 对 FP32 更敏感：FP32(noTF32)/FP16 = 3.37x，YOLO26s 为 2.59x；
- 官方 5.20 ms 是 T4 + FP16，A30 的绝对毫秒数不可直接对比；同卡、同精度下的相对差距有效；
- 与官方/YOLO26 对比时请统一 FP16；FP32 下 H2-DETR 相对 YOLO26s 约 2.1x；
- 该表为原 `GridSample` ONNX 的架构对比；TRT 10.x 部署应使用 gather 版本，其节点数更多，实际延迟请按部署模型复测；
- 第 9 节的静态 engine（batch=1）仅用于同条件延迟对比，本仓库 C++ 任务使用动态 batch engine。

10. TensorRT 10.x 精度验证（COCO2017val）

测试条件：A30 / TensorRT 10.16.1、FP32 动态 batch engine（max batch 16、2GB workspace）、COCO2017val 全量 5000 张、pycocotools bbox AP；ONNX Runtime 使用与 C++ 相同的预处理与解码协议。

| 推理路径 | AP | AP50 | AP75 |
|---|---:|---:|---:|
| ONNX Runtime（参考） | **0.5313** | 0.7055 | 0.5757 |
| 原 ONNX（含 `GridSample`），TRT batch=1 | 0.4949 | 0.6765 | 0.5385 |
| 原 ONNX（含 `GridSample`），TRT batch=1 noTF32 | 0.4949 | 0.6763 | 0.5382 |
| 原 ONNX（含 `GridSample`），TRT batch=16 | **0.3781** | 0.5448 | 0.4094 |
| gather ONNX（无 `GridSample`），TRT batch=1 | 0.5312 | 0.7055 | 0.5756 |
| gather ONNX（无 `GridSample`），TRT batch=16 | **0.5312** | 0.7054 | 0.5756 |

- ORT 参考 AP 与官方 H2-DETR-S 的 53.1 一致，说明 C++ 预处理、框解码与 COCO 评估协议正确；
- 原 ONNX 的问题：**batch=16 比 batch=1 低 11.7 AP**（与 D-FINE 相同的 `GridSample` 批量推理问题，H2-DETR 有 12 个 `GridSample`，均在 decoder cross-attention）；**batch=1 也比 ORT 低 3.6 AP**，`--noTF32` 结果相同可排除 TF32，说明 TensorRT 10.16 原生 `GridSample` 在 batch=1 下也不够准确；
- gather-bilinear 导出版本（`h2detr_s.dynamic.merged.gather.onnx`，0 个 `GridSample`、2390 个节点，I/O 不变）：ORT 下与原 ONNX 语义等价（最大置信度差 ≤1.4e-5）；TRT batch=1/16 均为 **AP 0.5312**，与 ORT 持平且不再随 batch 退化——**TRT 10.x 部署请使用该版本**；
- 受 `InferController` 异步 batching 影响，原 ONNX 的示例结果会随 batch 组合波动（同一组图 0~5 个框，ORT 为 3~6 个）；gather 版本无此问题。

</details>

</details>

<a id="docs-depth" name="docs-depth"></a>

<details>
<summary><b>深度估计</b> · Depth-Anything V1 / V2</summary>

> YOLO26-Depth 属于 YOLO26 系列，见 [YOLO26 系列](#docs-yolo26)。

<details>

<summary>Depth-Anything-V1支持</summary>

**1.** 前置条件

- **tensorRT >= 8.6**

**2.** 项目克隆

```shell
git clone https://github.com/LiheYoung/Depth-Anything.git
```

**3.** 预训练权重下载

- 下载链接（[Baidu Drive](https://pan.baidu.com/s/1VuNdh0N5afvpnaGqJ_Hnbw?pwd=1234)）

**4.** 修改代码，保证正确导出

```python
# ========== dpt.py ==========

# depth_anything/dpt.py第5行，注释
# from huggingface_hub import PyTorchModelHubMixin, hf_hub_download

# depth_anything/dpt.py第166行，forward函数
# return depth.squeeze(1)
# 修改为：

return depth
```

**5.** 导出 onnx 模型，在 Depth-Anything 项目下新建导出文件 `export.py`，内容如下：

```python
import torch
import argparse
import torch.onnx
from depth_anything.dpt import DPT_DINOv2

def export_model(encoder: str, load_from: str, image_shape: tuple):

    # Initializing model
    assert encoder in ['vits', 'vitb', 'vitl']
    if encoder == 'vits':
        depth_anything = DPT_DINOv2(encoder='vits', features=64, out_channels=[48, 96, 192, 384], localhub='localhub')
    elif encoder == 'vitb':
        depth_anything = DPT_DINOv2(encoder='vitb', features=128, out_channels=[96, 192, 384, 768], localhub='localhub')
    else:
        depth_anything = DPT_DINOv2(encoder='vitl', features=256, out_channels=[256, 512, 1024, 1024], localhub='localhub')

    total_params = sum(param.numel() for param in depth_anything.parameters())
    print('Total parameters: {:.2f}M'.format(total_params / 1e6))

    # Loading model weight
    depth_anything.load_state_dict(torch.load(load_from, map_location='cpu'), strict=True)

    depth_anything.eval()

    # Define dummy input data
    dummy_input = torch.ones(image_shape).unsqueeze(0)

    onnx_path = load_from.split('/')[-1].split('.pth')[0] + '.onnx'

    dynamic_batch = {"images": {0: "batch"}, "output": {0: "batch"}}

    # Export the PyTorch model to ONNX format
    torch.onnx.export(
        depth_anything,
        dummy_input,
        onnx_path,
        opset_version=17,
        input_names=["images"],
        output_names=["output"],
        dynamic_axes=None
    )

    import onnx
    model_onnx = onnx.load(onnx_path)

    # Simplify
    try:
        import onnxsim

        print(f"simplifying with onnxsim {onnxsim.__version__}...")
        model_onnx, check = onnxsim.simplify(model_onnx)
        assert check, "Simplified ONNX model could not be validated"
    except Exception as e:
        print(f"simplifier failure: {e}")

    onnx.save(model_onnx, f"depth_anything_{encoder}.sim.onnx")
    print(f"simplify done. onnx model save in depth_anything_{encoder}.sim.onnx")

    print(f"Model exported to {onnx_path}")

def main():
    parser = argparse.ArgumentParser(description="Export Depth DPT model to ONNX format")
    parser.add_argument("--encoder", type=str, choices=['vits', 'vitb', 'vitl'], help="Type of encoder to use ('vits', 'vitb', 'vitl')")
    parser.add_argument("--load_from", type=str, help="Path to the pre-trained model checkpoint")
    parser.add_argument("--image_shape", type=int, nargs=3, metavar=("channels", "height", "width"), help="Shape of the input image")
    args = parser.parse_args()

    export_model(args.encoder, args.load_from, tuple(args.image_shape))

if __name__ == "__main__":
    main()
```

```shell
cd Depth-Anything
python export.py --encoder vits --load_from depth_anything_vits14.pth --image_shape 3 518 518
```

**6.** engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cd tensorRT_Pro-Vision/workspace
bash depth_anything_build.sh
```

**7.** 执行

```shell
cd tensorRT_Pro-Vision
make depth_anything -j64
```

</details>

<details>

<summary>Depth-Anything-V2支持</summary>

**1.** 前置条件

- **tensorRT >= 8.6**

**2.** 项目克隆

```shell
git clone https://github.com/DepthAnything/Depth-Anything-V2.git
```

**3.** 预训练权重下载

- 下载链接（[Baidu Drive](https://pan.baidu.com/s/1VuNdh0N5afvpnaGqJ_Hnbw?pwd=1234)）

**4.** 修改代码，保证正确导出

```python
# ========== dpt.py ==========

# depth_anything_v2/dpt.py第184行，forward函数
# return depth.squeeze(1)
# 修改为：

return depth
```

**5.** 导出 onnx 模型，在 Depth-Anything-V2 项目下新建导出文件 `export.py`，内容如下：

```python
import torch
import argparse
from depth_anything_v2.dpt import DepthAnythingV2

def main():
    parser = argparse.ArgumentParser(description='Depth Anything V2')

    parser.add_argument('--input-size', type=int, default=518)
    parser.add_argument('--encoder', type=str, default='vits', choices=['vits', 'vitb', 'vitl', 'vitg'])

    args = parser.parse_args()

    # we are undergoing company review procedures to release Depth-Anything-Giant checkpoint
    model_configs = {
        'vits': {'encoder': 'vits', 'features': 64, 'out_channels': [48, 96, 192, 384]},
        'vitb': {'encoder': 'vitb', 'features': 128, 'out_channels': [96, 192, 384, 768]},
        'vitl': {'encoder': 'vitl', 'features': 256, 'out_channels': [256, 512, 1024, 1024]},
        'vitg': {'encoder': 'vitg', 'features': 384, 'out_channels': [1536, 1536, 1536, 1536]}
    }

    depth_anything = DepthAnythingV2(**model_configs[args.encoder])
    depth_anything.load_state_dict(torch.load(f'checkpoints/depth_anything_v2_{args.encoder}.pth', map_location='cpu'))
    depth_anything = depth_anything.to('cpu').eval()

    # Define dummy input data
    dummy_input = torch.ones((3, args.input_size, args.input_size)).unsqueeze(0)

    onnx_path = f'depth_anything_v2_{args.encoder}.onnx'

    dynamic_batch = {"images": {0: "batch"}, "output": {0: "batch"}}

    # Export the PyTorch model to ONNX format
    torch.onnx.export(
        depth_anything,
        dummy_input,
        onnx_path,
        opset_version=17,
        input_names=["images"],
        output_names=["output"],
        dynamic_axes=None
    )

    import onnx
    model_onnx = onnx.load(onnx_path)

    # Simplify
    try:
        import onnxsim

        print(f"simplifying with onnxsim {onnxsim.__version__}...")
        model_onnx, check = onnxsim.simplify(model_onnx)
        assert check, "Simplified ONNX model could not be validated"
    except Exception as e:
        print(f"simplifier failure: {e}")

    onnx.save(model_onnx, f"depth_anything_v2_{args.encoder}.sim.onnx")
    print(f"simplify done. onnx model save in depth_anything_v2_{args.encoder}.sim.onnx")

if __name__ == "__main__":
    main()
```

```shell
cd Depth-Anything-V2
python export.py --encoder vits --input-size 518
```

**6.** engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cd tensorRT_Pro-Vision/workspace
bash depth_anything_build.sh
```

**7.** 执行

```shell
cd tensorRT_Pro-Vision
make depth_anything -j64
```

</details>

</details>

<a id="docs-ocr" name="docs-ocr"></a>

<details>
<summary><b>OCR</b> · PP-OCRv4（det / cls / rec）</summary>

<details>
<summary>PP-OCRv4支持</summary>

1. 导出环境搭建

```shell
conda create --name paddleocr python=3.9
conda activate paddleocr
pip install shapely scikit-image imgaug pyclipper lmdb tqdm numpy==1.26.4 rapidfuzz onnxruntime
pip install "opencv-python<=4.6.0.66" "opencv-contrib-python<=4.6.0.66" cython "Pillow>=10.0.0" pyyaml requests
pip install paddlepaddle paddleocr paddle2onnx
```

2. 项目克隆

```shell
git clone https://github.com/PaddlePaddle/PaddleOCR.git
```

3. 预训练权重下载

- 参考：[🛠️ PP-OCR 系列模型列表（更新中）](https://github.com/PaddlePaddle/PaddleOCR?tab=readme-ov-file#%EF%B8%8F-pp-ocr-%E7%B3%BB%E5%88%97%E6%A8%A1%E5%9E%8B%E5%88%97%E8%A1%A8%E6%9B%B4%E6%96%B0%E4%B8%AD)

4. 导出 onnx 模型，具体流程请参考：[PaddleOCR-PP-OCRv4推理详解及部署实现（上）](https://blog.csdn.net/qq_40672115/article/details/140571346)

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cd tensorRT_Pro-Vision/workspace
bash ocr_build.sh
```

6. 执行

```shell
make ppocr -j64
```

</details>

</details>

<a id="docs-lane" name="docs-lane"></a>

<details>
<summary><b>车道线检测</b> · LaneATT / CLRNet / CLRerNet</summary>

<details>
<summary>LaneATT支持</summary>

1. 导出环境搭建

```shell
conda create -n laneatt python=3.10
conda activate laneatt
pip install torch==2.0.1 torchvision==0.15.2 torchaudio==2.0.2
pip install pyyaml opencv-python scipy imgaug numpy==1.26.4 tqdm p_tqdm ujson scikit-learn tensorboard
pip install onnx onnxruntime onnx-simplifier
```

2. 项目克隆

```shell
git clone https://github.com/lucastabelini/LaneATT.git
```

3. 预训练权重下载

```shell
gdown "https://drive.google.com/uc?id=1R638ou1AMncTCRvrkQY6I-11CPwZy23T" # main experiments on TuSimple, CULane and LLAMAS (1.3 GB)
unzip laneatt_experiments.zip
```

4. 导出 onnx 模型，在 laneatt-main 新建导出文件 `export.py` 内容如下：

```python
import torch
from lib.models.laneatt import LaneATT

class LaneATTONNX(torch.nn.Module):
    def __init__(self, model):
        super(LaneATTONNX, self).__init__()
        # Params
        self.fmap_h = model.fmap_h  # 11
        self.fmap_w = model.fmap_w  # 20
        self.anchor_feat_channels = model.anchor_feat_channels  # 64
        self.anchors = model.anchors
        self.cut_xs = model.cut_xs
        self.cut_ys = model.cut_ys
        self.cut_zs = model.cut_zs
        self.invalid_mask = model.invalid_mask
        # Layers
        self.feature_extractor = model.feature_extractor
        self.conv1 = model.conv1
        self.cls_layer = model.cls_layer
        self.reg_layer = model.reg_layer
        self.attention_layer = model.attention_layer

        # Exporting the operator eye to ONNX opset version 11 is not supported
        attention_matrix = torch.eye(1000)
        self.non_diag_inds = torch.nonzero(attention_matrix == 0., as_tuple=False)
        self.non_diag_inds = self.non_diag_inds[:, 1] + 1000 * self.non_diag_inds[:, 0]  # 999000

        self.anchor_parts_1 = self.anchors[:, 2:4]
        self.anchor_parts_2 = self.anchors[:, 4:]

    def forward(self, x):
        batch_features = self.feature_extractor(x)
        batch_features = self.conv1(batch_features)
        # batch_anchor_features = self.cut_anchor_features(batch_features)
        # batchx15360
        batch_anchor_features = batch_features.reshape(-1, int(batch_features.numel()))
        # h, w = batch_features.shape[2:4]  # 12, 20
        indices = self.cut_xs + 20 * self.cut_ys + 12 * 20 * self.cut_zs
        batch_anchor_features = batch_anchor_features[:, indices].\
            view(-1, 1000, self.anchor_feat_channels, self.fmap_h, 1)
        # batch_anchor_features[self.invalid_mask] = 0
        batch_anchor_features = batch_anchor_features * torch.logical_not(self.invalid_mask)

        # Join proposals from all images into a single proposals features batch
        # batchx1000x704
        batch_anchor_features = batch_anchor_features.view(-1, 1000, self.anchor_feat_channels * self.fmap_h)

        # Add attention features
        softmax = torch.nn.Softmax(dim=2)
        # batchx1000x999
        scores = self.attention_layer(batch_anchor_features)
        attention = softmax(scores)
        # bs, _, _ = scores.shape
        bs, _, _ =scores.shape
        attention_matrix = torch.zeros(bs, 1000 * 1000, device=x.device)
        attention_matrix[:, self.non_diag_inds] = attention.reshape(-1, int(attention.numel()))
        attention_matrix = attention_matrix.view(-1, 1000, 1000)
        attention_features = torch.matmul(torch.transpose(batch_anchor_features, 1, 2),
                                          torch.transpose(attention_matrix, 1, 2)).transpose(1, 2)
        batch_anchor_features = torch.cat((attention_features, batch_anchor_features), dim=2)

        # Predict
        cls_logits = self.cls_layer(batch_anchor_features)
        reg = self.reg_layer(batch_anchor_features)

        anchor_expanded_1 = self.anchor_parts_1.repeat(reg.shape[0], 1, 1)
        anchor_expanded_2 = self.anchor_parts_2.repeat(reg.shape[0], 1, 1)

        # Add offsets to anchors (1000, 2+2+73)
        reg_proposals = torch.cat([softmax(cls_logits), anchor_expanded_1, anchor_expanded_2 + reg], dim=2)

        return reg_proposals

def export_onnx(onnx_file_path):
    # e.g. laneatt_r18_culane
    backbone_name = 'resnet18'
    checkpoint_file_path = 'experiments/laneatt_r18_culane/models/model_0015.pt'
    anchors_freq_path = 'data/culane_anchors_freq.pt'

    # Load specified checkpoint
    model = LaneATT(backbone=backbone_name, anchors_freq_path=anchors_freq_path, topk_anchors=1000)
    checkpoint = torch.load(checkpoint_file_path)
    model.load_state_dict(checkpoint['model'])
    model.eval()

    # Export to ONNX
    onnx_model = LaneATTONNX(model)

    dummy_input = torch.randn(1, 3, 360, 640)
    dynamic_batch = {'images': {0: 'batch'}, 'output': {0: 'batch'}}
    torch.onnx.export(
        onnx_model,
        dummy_input,
        onnx_file_path,
        input_names=["images"],
        output_names=["output"],
        dynamic_axes=dynamic_batch
    )

    import onnx
    model_onnx = onnx.load(onnx_file_path)

    # Simplify
    try:
        import onnxsim

        print(f"simplifying with onnxsim {onnxsim.__version__}...")
        model_onnx, check = onnxsim.simplify(model_onnx)
        assert check, "Simplified ONNX model could not be validated"
    except Exception as e:
        print(f"simplifier failure: {e}")

    onnx.save(model_onnx, "laneatt.sim.onnx")
    print(f"simplify done. onnx model save in laneatt.sim.onnx")

if __name__ == '__main__':
    export_onnx('./laneatt.onnx')
```

```shell
cd laneatt-main
conda activate laneatt
python export.py
```

5. engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cd tensorRT_Pro-Vision/workspace
bash lane_build.sh
```

</details>

<details>
<summary>CLRNet支持</summary>

**1.** 前置条件

- **tensorRT >= 8.6**

**2.** 导出环境搭建

```shell
conda create -n clrnet python=3.9
conda activate clrnet
pip install torch==2.0.1 torchvision==0.15.2 torchaudio==2.0.2
pip install pandas addict scikit-learn opencv-python pytorch_warmup scikit-image tqdm p_tqdm
pip install imgaug yapf timm pathspec pthflops
pip install numpy==1.26.4 mmcv==1.2.5 albumentations==0.4.6 ujson==1.35 Shapely==2.0.5
pip install onnx onnx-simplifier onnxruntime
```

**3.** 项目克隆

```shell
git clone https://github.com/Turoad/CLRNet.git
```

**4.** 预训练权重下载

- 下载链接（[Baidu Drive](https://pan.baidu.com/s/1rqXG6VXvzNeI-4Jl_vwKJQ?pwd=lane)）

**5.** 导出 onnx 模型，在 clrnet-main 新建导出文件 `export.py` 内容如下：

```python
import math
import torch
import torch.nn.functional as F
from clrnet.utils.config import Config
from mmcv.parallel import MMDataParallel
from clrnet.models.registry import build_net

class CLRNetONNX(torch.nn.Module):
    def __init__(self, model):
        super(CLRNetONNX, self).__init__()
        self.backbone = model.backbone
        self.neck     = model.neck
        self.head     = model.heads

    def forward(self, x):
        x = self.backbone(x)
        x = self.neck(x)
        batch_features = list(x[len(x) - self.head.refine_layers:])
        # 1x64x10x25+1x64x20x50+1x64x40x100
        batch_features.reverse()
        batch_size = batch_features[-1].shape[0]

        # 1x192x78
        priors = self.head.priors.repeat(batch_size, 1, 1)
        # 1x192x36
        priors_on_featmap = self.head.priors_on_featmap.repeat(batch_size, 1, 1)

        prediction_lists = []
        prior_features_stages = []
        for stage in range(self.head.refine_layers):
            # 1. anchor ROI pooling
            num_priors = int(priors_on_featmap.shape[1])
            prior_xs = torch.flip(priors_on_featmap, dims=[2])
            batch_prior_features = self.head.pool_prior_features(
                batch_features[stage], num_priors, prior_xs)
            prior_features_stages.append(batch_prior_features)

            # 2. ROI gather
            fc_features = self.head.roi_gather(prior_features_stages,
                                               batch_features[stage], stage)

            # 3. cls and reg head
            # fc_features = fc_features.view(num_priors, batch_size, -1).reshape(batch_size * num_priors, self.head.fc_hidden_dim)
            fc_features = fc_features.view(num_priors, -1, 64).reshape(-1, self.head.fc_hidden_dim)

            cls_features = fc_features.clone()
            reg_features = fc_features.clone()
            for cls_layer in self.head.cls_modules:
                cls_features = cls_layer(cls_features)
            for reg_layer in self.head.reg_modules:
                reg_features = reg_layer(reg_features)

            cls_logits = self.head.cls_layers(cls_features)
            reg = self.head.reg_layers(reg_features)

            # cls_logits = cls_logits.reshape(batch_size, -1, cls_logits.shape[1]) # (B, num_priors, 2)
            cls_logits = cls_logits.reshape(-1, 192, 2) # (B, num_priors, 2)
            # add softmax
            softmax = torch.nn.Softmax(dim=2)
            cls_logits = softmax(cls_logits)
            # reg = reg.reshape(batch_size, -1, reg.shape[1])
            reg = reg.reshape(-1, 192, 76)

            predictions = priors.clone()
            predictions[:, :, :2] = cls_logits
            predictions[:, :, 2:5] += reg[:, :, :3]
            # add n_strips * length
            # predictions[:, :, 5] = reg[:, :, 3] # length
            predictions[:, :, 5] = reg[:, :, 3] * self.head.n_strips # length

            def tran_tensor(t):
                return t.unsqueeze(2).clone().repeat(1, 1, self.head.n_offsets)

            batch_size = reg.shape[0]
            predictions[..., 6:] = (
                tran_tensor(predictions[..., 3]) * (self.head.img_w - 1) +
                ((1 - self.head.prior_ys.repeat(batch_size, num_priors, 1) -
                  tran_tensor(predictions[..., 2])) * self.head.img_h /
                 torch.tan(tran_tensor(predictions[..., 4]) * math.pi + 1e-5))) / (self.head.img_w - 1)

            prediction_lines = predictions.clone()
            predictions[..., 6:] += reg[..., 4:]

            prediction_lists.append(predictions)

            if stage != self.head.refine_layers - 1:
                priors = prediction_lines.detach().clone()
                priors_on_featmap = priors[..., 6 + self.head.sample_x_indexs]

        return prediction_lists[-1]

def export_onnx(onnx_file_path):
    # e.g. clrnet_culane_r18
    cfg = Config.fromfile("configs/clrnet/clr_resnet18_culane.py")
    checkpoint_file_path = "culane_r18.pth"
    # load checkpoint
    net = build_net(cfg)
    net = MMDataParallel(net, device_ids=range(1)).cuda()
    pretrained_model = torch.load(checkpoint_file_path)
    net.load_state_dict(pretrained_model['net'], strict=False)
    net.eval()
    model = net.to("cpu")

    onnx_model = CLRNetONNX(model.module)
    # Export to ONNX
    dummy_input = torch.randn(1, 3 ,320, 800)
    dynamic_batch = {'images': {0: 'batch'}, 'output': {0: 'batch'}}
    torch.onnx.export(
        onnx_model,
        dummy_input,
        onnx_file_path,
        input_names=["images"],
        output_names=["output"],
        opset_version=17,
        dynamic_axes=dynamic_batch
    )
    print(f"finished export onnx model")

    import onnx
    model_onnx = onnx.load(onnx_file_path)
    onnx.checker.check_model(model_onnx)    # check onnx model

    # Simplify
    try:
        import onnxsim

        print(f"simplifying with onnxsim {onnxsim.__version__}...")
        model_onnx, check = onnxsim.simplify(model_onnx)
        assert check, "Simplified ONNX model could not be validated"
    except Exception as e:
        print(f"simplifier failure: {e}")

    onnx.save(model_onnx, "clrnet.sim.onnx")
    print(f"simplify done. onnx model save in clrnet.sim.onnx")

if __name__ == "__main__":
    export_onnx("./clrnet.onnx")
```

```shell
cd clrnet-main
conda activate clrnet
python export.py
```

**5.** engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cd tensorRT_Pro-Vision/workspace
bash lane_build.sh
```

</details>

<details>
<summary>CLRerNet支持</summary>

**1.** 前置条件

- **tensorRT >= 8.6**

**2.** 导出环境搭建

```shell
conda create -n clrernet python=3.8
conda activate clrernet
pip install torch==2.0.1 torchvision==0.15.2 torchaudio==2.0.2
pip install -U openmim==0.3.3
mim install mmcv-full==1.7.0
pip install albumentations==0.4.6 p_tqdm==1.3.3 yapf==0.40.1 mmdet==2.28.0
pip install pytest pytest-cov tensorboard
pip install onnx onnx-simplifier onnxruntime
```

**3.** 项目克隆

```shell
git clone https://github.com/hirotomusiker/CLRerNet.git
```

**4.** 预训练权重下载

- 下载链接（[Baidu Drive](https://pan.baidu.com/s/1_rszDtajwTpvH1O_OPFR9A?pwd=lane)）

**5.** 导出 onnx 模型，在 clrernet-main 新建导出文件 `export.py` 内容如下：

```python
import torch
from mmcv import Config
from mmdet.models import build_detector
from mmcv.runner import load_checkpoint

class CLRerNetONNX(torch.nn.Module):
    def __init__(self, model):
        super(CLRerNetONNX, self).__init__()
        self.model = model
        self.bakcbone = model.backbone
        self.neck     = model.neck
        self.head     = model.bbox_head

    def forward(self, x):
        x = self.bakcbone(x)
        x = self.neck(x)

        batch = x[0].shape[0]
        feature_pyramid = list(x[len(x) - self.head.refine_layers:])
        # 1x64x10x25+1x64x20x50+1x64x40x100
        feature_pyramid.reverse()

        _, sampled_xs = self.head.anchor_generator.generate_anchors(
            self.head.anchor_generator.prior_embeddings.weight,
            self.head.prior_ys,
            self.head.sample_x_indices,
            self.head.img_w,
            self.head.img_h
        )

        anchor_params = self.head.anchor_generator.prior_embeddings.weight.clone().repeat(batch, 1, 1)
        priors_on_featmap = sampled_xs.repeat(batch, 1, 1)

        predictions_list = []
        pooled_features_stages = []
        for stage in range(self.head.refine_layers):
            # 1. anchor ROI pooling
            prior_xs = priors_on_featmap
            pooled_features = self.head.pool_prior_features(feature_pyramid[stage], prior_xs)
            pooled_features_stages.append(pooled_features)

            # 2. ROI gather
            fc_features = self.head.attention(pooled_features_stages, feature_pyramid, stage)
            # fc_features = fc_features.view(self.head.num_priors, batch, -1).reshape(batch * self.head.num_priors, self.head.fc_hidden_dim)
            fc_features = fc_features.view(self.head.num_priors, -1, 64).reshape(-1, self.head.fc_hidden_dim)

            # 3. cls and reg head
            cls_features = fc_features.clone()
            reg_features = fc_features.clone()
            for cls_layer in self.head.cls_modules:
                cls_features = cls_layer(cls_features)
            for reg_layer in self.head.reg_modules:
                reg_features = reg_layer(reg_features)

            cls_logits = self.head.cls_layers(cls_features)
            # cls_logits = cls_logits.reshape(batch, -1, cls_logits.shape[1])
            cls_logits = cls_logits.reshape(-1, 192, 2)

            reg = self.head.reg_layers(reg_features)
            # reg = reg.reshape(batch, -1, reg.shape[1])
            reg = reg.reshape(-1, 192, 76)

            # 4. reg processing
            anchor_params += reg[:, :, :3]
            updated_anchor_xs, _ = self.head.anchor_generator.generate_anchors(
                anchor_params.view(-1, 3),
                self.head.prior_ys,
                self.head.sample_x_indices,
                self.head.img_w,
                self.head.img_h
            )
            # updated_anchor_xs = updated_anchor_xs.view(batch, self.head.num_priors, -1)
            updated_anchor_xs = updated_anchor_xs.view(-1, 192, 72)
            reg_xs = updated_anchor_xs + reg[..., 4:]

            # start_y, start_x, theta
            # some problem.
            # anchor_params[:, :, 0] = 1.0 - anchor_params[:, :, 0]
            # anchor_params_ = anchor_params.clone()
            # anchor_params_[:, :, 0] = 1.0 - anchor_params_[:, :, 0]
            # print(f"anchor_params.shape = {anchor_params_.shape}")

            softmax = torch.nn.Softmax(dim=2)
            cls_logits = softmax(cls_logits)
            reg[:, :, 3:4] = reg[:, :, 3:4] * self.head.n_strips
            predictions = torch.concat([cls_logits, anchor_params, reg[:, :, 3:4], reg_xs], dim=2)
            # predictions = torch.concat([cls_logits, anchor_params_, reg[:, :, 3:4], reg_xs], dim=2)

            predictions_list.append(predictions)

            if stage != self.head.refine_layers - 1:
                anchor_params = anchor_params.detach().clone()
                priors_on_featmap = updated_anchor_xs.detach().clone()[
                    ..., self.head.sample_x_indices
                ]

        return predictions_list[-1]


if __name__ == "__main__":

    cfg = Config.fromfile("configs/clrernet/culane/clrernet_culane_dla34.py")
    model = build_detector(cfg.model, test_cfg=cfg.get("test_cfg"))
    load_checkpoint(model, "clrernet_culane_dla34.pth", map_location="cpu")

    model.eval()
    model = model.to("cpu")

    # Export to ONNX
    onnx_model = CLRerNetONNX(model)

    dummy_input = torch.randn(1, 3, 320, 800)

    dynamic_batch = {'images': {0: 'batch'}, 'output': {0: 'batch'}}
    torch.onnx.export(
        onnx_model,
        dummy_input,
        "model.onnx",
        input_names=["images"],
        output_names=["output"],
        opset_version=17,
        dynamic_axes=dynamic_batch
    )
    print(f"finished export onnx model")

    import onnx
    model_onnx = onnx.load("model.onnx")
    onnx.checker.check_model(model_onnx)    # check onnx model

    # Simplify
    try:
        import onnxsim

        print(f"simplifying with onnxsim {onnxsim.__version__}...")
        model_onnx, check = onnxsim.simplify(model_onnx)
        assert check, "Simplified ONNX model could not be validated"
    except Exception as e:
        print(f"simplifier failure: {e}")

    onnx.save(model_onnx, "clrernet.sim.onnx")
    print(f"simplify done. onnx model save in clrernet.sim.onnx")
```

```shell
cd clrernet-main
conda activate clrernet
python export.py
```

**5.** engine 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cd tensorRT_Pro-Vision/workspace
bash lane_build.sh
```

</details>

</details>

<a id="docs-pose-track" name="docs-pose-track"></a>

<details>
<summary><b>姿态估计与跟踪</b> · RTMO / ByteTrack</summary>

<details>

<summary>RTMO支持</summary>

1. 前置条件

- **tensorRT >= 8.6**

2. RTMO 导出环境搭建

```shell
conda create -n mmpose python=3.9
conda activate mmpose
pip install torch==2.0.1 torchvision==0.15.2 torchaudio==2.0.2 --index-url https://download.pytorch.org/whl/cu118
pip install -U openmim
mim install mmengine
mim install "mmcv>=2.0.0rc2"
mim install "mmpose>=1.1.0"
pip install mmdeploy==1.3.1
pip install mmdeploy-runtime==1.3.1
```

3. 项目克隆

```shell
git clone https://github.com/open-mmlab/mmpose.git
```

4. 预训练权重下载

- 参考：[https://github.com/open-mmlab/mmpose/tree/main/projects/rtmo-model-zoo](https://github.com/open-mmlab/mmpose/tree/main/projects/rtmo#%EF%B8%8F-model-zoo)

5. 导出 onnx 模型，在 mmpose-main 新建导出文件 `export.py` 内容如下：

```python
import torch
from mmpose.apis import init_model
from mmpose.structures.bbox import bbox_xyxy2cs

class MyModel(torch.nn.Module):
    def __init__(self) -> None:
        super().__init__()
        self.model = init_model(config_file, checkpoint_file, device=device)
        test_cfg = {'input_size': (640, 640)}
        self.model.neck.switch_to_deploy(test_cfg)
        self.model.head.switch_to_deploy(test_cfg)
        self.model.head.dcc.switch_to_deploy(test_cfg)

    def forward(self, x):
        x = self.model.backbone(x)
        x = self.model.neck(x)
        cls_scores, bbox_preds, _, kpt_vis, pose_vecs = self.model.head(x)[:5]
        scores = self.model.head._flatten_predictions(cls_scores).sigmoid()
        flatten_bbox_preds = self.model.head._flatten_predictions(bbox_preds)
        flatten_pose_vecs  = self.model.head._flatten_predictions(pose_vecs)
        flatten_kpt_vis    = self.model.head._flatten_predictions(kpt_vis).sigmoid()
        bboxes = self.model.head.decode_bbox(flatten_bbox_preds, self.model.head.flatten_priors,
                                             self.model.head.flatten_stride)
        dets      = torch.cat([bboxes, scores], dim=2)
        grids     = self.model.head.flatten_priors
        bbox_cs   = torch.cat(bbox_xyxy2cs(dets[..., :4], self.model.head.bbox_padding), dim=-1)
        keypoints = self.model.head.dcc.forward_test(flatten_pose_vecs, bbox_cs, grids)
        pred_kpts = torch.cat([keypoints, flatten_kpt_vis.unsqueeze(-1)], dim=-1)
        bs, bboxes, ny, nx = map(int, pred_kpts.shape)
        bs = -1
        pred_kpts = pred_kpts.view(bs, bboxes, ny*nx)
        return torch.cat([dets, pred_kpts], dim=2)

if __name__ == "__main__":

    device = "cpu"
    config_file     = "configs/body_2d_keypoint/rtmo/body7/rtmo-s_8xb32-600e_body7-640x640.py"
    checkpoint_file = "rtmo-s_8xb32-600e_body7-640x640-dac2bf74_20231211.pth"

    model = MyModel()
    model.eval()

    x = torch.zeros(1, 3, 640, 640, device=device)
    dynamic_batch = {'images': {0: 'batch'}, 'output': {0: 'batch'}}
    torch.onnx.export(
        model,
        (x,),
        "rtmo-s_8xb32-600e_body7-640x640.onnx",
        input_names=["images"],
        output_names=["output"],
        opset_version=17,
        dynamic_axes=dynamic_batch
    )

    # Checks
    import onnx
    model_onnx = onnx.load("rtmo-s_8xb32-600e_body7-640x640.onnx")
    # onnx.checker.check_model(model_onnx)    # check onnx model

    # Simplify
    try:
        import onnxsim

        print(f"simplifying with onnxsim {onnxsim.__version__}...")
        model_onnx, check = onnxsim.simplify(model_onnx)
        assert check, "Simplified ONNX model could not be validated"
    except Exception as e:
        print(f"simplifier failure: {e}")

    onnx.save(model_onnx, "rtmo-s_8xb32-600e_body7-640x640.onnx")
    print(f"simplify done.")
```

```shell
cd mmpose-main
conda activate mmpose
python export.py
```

6. engien 生成

**Engine 生成**：利用 `trtexec` 工具生成 engine

```shell
cp mmpose/rtmo-s_8xb32-600e_body7-640x640.onnx tensorRT_Pro-Vision/workspace
cd tensorRT_Pro-Vision/workspace
# 取消 build.sh 中 rtmo engine 生成的注释
bash build.sh
```

7. 执行

```shell
make rtmo -j64
```

</details>

<details>
<summary>ByteTrack支持</summary>

1. 说明

代码 copy 自：[https://github.com/CYYAI/AiInfer/tree/main/utils/tracker/ByteTracker](https://github.com/CYYAI/AiInfer/tree/main/utils/tracker/ByteTracker)

以 YOLOv8 作为检测器实现基本跟踪功能（其它检测器也行）

2. demo 演示

```shell
cd tensorRT_Pro-Vision
make bytetrack -j64
```

</details>

</details>

<a id="docs-plugins" name="docs-plugins"></a>

<details>
<summary><b>自定义插件</b> · LayerNorm</summary>

<details>

<summary>LayerNorm Plugin支持</summary>

1. 说明

* 当需要在低版本的 tensorRT 中解析 LayerNorm 算子时可以通过该插件支持
* LayerNorm 插件实现代码 copy 自 [CUDA-BEVFusion/src/plugins/custom_layernorm.cu](https://github.com/NVIDIA-AI-IOT/Lidar_AI_Solution/blob/master/CUDA-BEVFusion/src/plugins/custom_layernorm.cu)，代码进行了略微修改
* LayerNorm 插件的封装在推理时存在一些问题，因此并未使用

2. libcustom_layernorm.so 生成

```shell
cd tensorRT_Pro-Vision
mkdir build && cd build
cmake .. && make -j64
cp libcustom_layernorm.so ../workspace
```

3. ONNX 模型修改（RTMO 为例说明，其它模型类似）

利用 onnx_graphsurgeon 修改原始 LayerNorm 的 op_type，代码如下：

```python
import onnx
import onnx_graphsurgeon as gs

# 加载 ONNX 模型
input_model_path = "rtmo-s_8xb32-600e_body7-640x640.onnx"
output_model_path = "rtmo-s_8xb32-600e_body7-640x640.plugin.onnx"
graph = gs.import_onnx(onnx.load(input_model_path))

# 遍历图中的所有节点
for node in graph.nodes:
    if node.op == "LayerNormalization":
        node.op = "CustomLayerNormalization"
        # 添加自定义属性
        node.attrs["name"] = "LayerNormPlugin"
        node.attrs["info"] = "This is custom LayerNormalization node"

# 删除无用的节点和张量
graph.cleanup()

# 导出修改后的模型
onnx.save(gs.export_onnx(graph), output_model_path)
```

4. engine 生成

利用 **trtexec** 工具加载插件解析 ONNX，新建 build.sh 脚本文件并执行，内容如下：

```shell
#! /usr/bin/bash

TRTEXEC=/home/jarvis/lean/TensorRT-8.5.1.7/bin/trtexec

# export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/home/jarvis/lean/TensorRT-8.5.1.7/lib

${TRTEXEC} \
  --onnx=rtmo-s_8xb32-600e_body7-640x640.plugin.onnx \
  --plugins=libcustom_layernorm.so \
  --minShapes=images:1x3x640x640 \
  --optShapes=images:1x3x640x640 \
  --maxShapes=images:4x3x640x640 \
  --memPoolSize=workspace:2048 \
  --saveEngine=rtmo-s_8xb32-600e_body7-640x640.plugin.FP32.trtmodel \
  > trtexec_output.log 2>&1
```

</details>

</details>

<a id="gallery" name="gallery"></a>

## Task Gallery

<div align="center">
  <img src="./assets/task_gallery.jpg" width="100%" alt="tensorRT_Pro-Vision 9 类任务推理示例">
</div>

<a id="architecture" name="architecture"></a>

## Architecture

所有任务共享同一套异步推理骨架，模型差异只体现在预处理与后处理：

```text
src/main.cpp                  CLI 任务分发
src/application/app_*.cpp     每个任务的入口：编译/加载 engine、测试、可视化
src/application/app_<task>/   模型专属实现
    <task>.hpp                Infer 接口：commit / commits
    <task>.cpp                继承 InferController：preprocess + worker
    <task>_decode.cu          后处理 CUDA kernel
src/tensorRT/
    builder/                  TRT::compile：FP32 / FP16 / INT8
    infer/                    TRT::load_infer：engine 加载与推理
    common/                   Tensor、InferController、预处理 kernel、内存池
```

**新增一个任务只需要三步：**

1. 在 `<task>.hpp` 中定义 `Infer` 接口；
2. 在 `<task>.cpp` 中实现 `preprocess()` 与 `worker()`；
3. 在 `<task>.cu` 中添加后处理 kernel，并在 `src/main.cpp` 注册任务。

<a id="api" name="api"></a>

## API

<details>
<summary>编译接口</summary>

```cpp
TRT::compile(
    mode,                       // FP32、FP16、INT8
    test_batch_size,            // max batch size
    onnx_file,                  // source
    model_file,                 // save to
    {},                         // redefine the input shape
    int8process,                // the recall function for calibration
    "inference",                // the dir where the image data is used for calibration
    ""                          // the dir where the data generated from calibration is saved (a.k.a where to load the calibration data.)
);
```
* TRT 原编译接口，支持 FP32、FP16、INT8 编译
* 模型的编译工作也可以通过 `trtexec` 工具完成
</details>

<details>
<summary>推理接口</summary>

```cpp
// 创建推理引擎在 0 号显卡上
auto engine = YoloPose::create_infer(
    engine_file,                    // engine file
    deviceid,                       // gpu id
    0.25f,                          // confidence threshold
    0.45f,                          // nms threshold
    YoloPose::NMSMethod::FastGPU,   // NMS method, fast GPU / CPU
    1024,                           // max objects
    false                           // preprocess use multi stream
);

// 加载图像
auto image = cv::imread("inference/car.jpg");

// 推理并获取结果
auto boxes = engine->commit(image).get()  // 得到的是 vector<Box>
```

</details>

## References

- [https://github.com/shouxieai/tensorRT_Pro](https://github.com/shouxieai/tensorRT_Pro)
- [https://github.com/shouxieai/infer](https://github.com/shouxieai/infer)
- [https://github.com/ultralytics/ultralytics](https://github.com/ultralytics/ultralytics)

## License

[MIT License](LICENSE) © 2023 WenGuang Zhou
