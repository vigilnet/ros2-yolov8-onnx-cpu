# ROS2 YOLOv8 ONNX Runtime 目标检测节点

一个基于ROS2 Humble的YOLOv8目标检测推理节点，使用ONNX Runtime进行高效推理，CPU版本。

## 功能特性

- 🚀 基于YOLOv8的实时目标检测
- 📦 使用ONNX Runtime进行模型推理
- 🖼️ 自动扫描并处理指定目录下的图像
- 🎨 可视化检测结果，包含边界框和类别标签
- 📊 显示推理时间统计

## 项目结构

```
ros_yolo8_onnx/
├── src/
│   └── yolo_inference_node/
│       ├── CMakeLists.txt
│       ├── package.xml
│       ├── include/
│       │   └── inference.h
│       ├── src/
│       │   ├── yolo_ros2_node.cpp
│       │   └── inference.cpp
│       ├── resource/
│       │   ├── coco.yaml
│       │   └── yolov8n.onnx
│       └── images/
│           ├── bus.jpg
│           └── test.jpg
├── doc/
│   └── 教程.pdf
├── .vscode/
│   └── (VSCode配置)
├── build/
├── install/
└── log/
```

## 环境要求

- **ROS2**: Humble Hawksbill
- **ONNX Runtime**: 1.23.1
- **OpenCV**: 4.5+
- **CMake**: 3.8+

## 安装与配置

### 1. 创建工作空间

```bash
mkdir -p ~/ros2_ws/src
cd ~/ros2_ws/src
```

### 2. 创建ROS2包

```bash
ros2 pkg create --build-type ament_cmake yolo_inference_node --dependencies rclcpp opencv-dev
```

### 3. 下载依赖文件

#### ONNX Runtime库
```bash
# 下载ONNX Runtime 1.23.1 Linux x64版本
wget https://github.com/microsoft/onnxruntime/releases/download/v1.23.1/onnxruntime-linux-x64-1.23.1.tgz
tar -xzf onnxruntime-linux-x64-1.23.1.tgz
mv onnxruntime-linux-x64-1.23.1 src/yolo_inference_node/
```

#### YOLOv8模型和配置文件
- 下载 `yolov8n.onnx` 模型文件到 `resource/` 目录
- 下载 `coco.yaml` 类别文件到 `resource/` 目录
- 准备测试图片到 `images/` 目录

### 4. 获取源代码

将以下文件放入对应目录：
- `src/yolo_ros2_node.cpp` - 主节点文件
- `src/inference.cpp` - 推理实现
- `include/inference.h` - 头文件

## 编译项目

```bash
cd ~/ros2_ws
colcon build
source install/setup.bash
```

## 使用方法

### 运行目标检测节点

```bash
ros2 run yolo_inference_node yolo_ros2_node
```

节点将自动：
1. 加载YOLOv8 ONNX模型
2. 读取COCO类别标签
3. 扫描images目录下的所有图片
4. 执行目标检测并显示结果

### 输出示例

```
[INFO] [1760603895.061176238] [yolo_inference_node]: Reading coco.yaml from: /path/to/coco.yaml
[INFO] [1760603895.292533177] [yolo_inference_node]: Looking for images in: /path/to/images
[YOLO_V8(CPU)]: 12.506ms pre-process, 113.451ms inference, 2.302ms post-process
```

## 配置说明

### 模型参数

在 `yolo_ros2_node.cpp` 中可以调整以下参数：

```cpp
params.rectConfidenceThreshold = 0.1;  // 置信度阈值
params.iouThreshold = 0.5;             // IoU阈值
params.imgSize = { 640, 640 };         // 输入图像尺寸
```

### CUDA加速

要启用CUDA加速，在编译时定义 `USE_CUDA` 宏：

```cpp
#ifdef USE_CUDA
    params.cudaEnable = true;
#endif
```
并在导出.pt文件至.onnx模型时，选择导出结构为cuda

## 自定义模型

要使用自定义训练的YOLOv8模型：

1. 将自定义的 `.onnx` 模型文件放入 `resource/` 目录
2. 更新 `coco.yaml` 中的类别名称
3. 修改代码中的模型路径

## 故障排除

### 常见问题

1. **模型加载失败**
   - 检查ONNX模型文件路径是否正确
   - 验证ONNX Runtime库版本兼容性

2. **图片读取失败**
   - 确认图片文件存在于 `images/` 目录
   - 检查文件权限和路径

3. **编译错误**
   - 确保所有依赖项已正确安装
   - 检查CMakeLists.txt中的路径配置

## 许可证

本项目基于MIT许可证开源，欢迎贡献代码！

## 贡献

欢迎提交Issue和Pull Request来改进这个项目！

## 联系方式

如有问题，请通过GitHub Issues联系我们。
