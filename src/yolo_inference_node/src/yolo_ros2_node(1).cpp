#include <iostream>
#include <iomanip>
#include "inference.h"
#include <filesystem>
#include <fstream>
#include <random>

#include <ament_index_cpp/get_package_share_directory.hpp>
#include <rclcpp/rclcpp.hpp>
#include <opencv2/opencv.hpp>

class YoloNode : public rclcpp::Node
{
public:
    YoloNode() : Node("yolo_inference_node")
    {
        // 初始化YOLO模型
        this->initialize_yolo();
        // 运行推理
        this->run_inference();
    }

private:
    void initialize_yolo()
    {
        yolo_detector_ = new YOLO_V8;

        std::string package_share_directory = ament_index_cpp::get_package_share_directory("yolo_inference_node");
        std::string coco_yaml_path = package_share_directory + "/resource/coco.yaml";
        std::string model_path = package_share_directory + "/resource/yolov8n.onnx";

        RCLCPP_INFO(this->get_logger(), "Reading coco.yaml from: %s", coco_yaml_path.c_str());
        ReadCocoYaml(yolo_detector_, coco_yaml_path);

        DL_INIT_PARAM params;
        params.rectConfidenceThreshold = 0.1;
        params.iouThreshold = 0.5;
        params.modelPath = model_path;
        params.imgSize = { 640, 640 };
#ifdef USE_CUDA
        params.cudaEnable = true;
        params.modelType = YOLO_DETECT_V8;
#else
        params.modelType = YOLO_DETECT_V8;
        params.cudaEnable = false;
#endif
        yolo_detector_->CreateSession(params);
    }

    void run_inference()
    {
        std::string package_share_directory = ament_index_cpp::get_package_share_directory("yolo_inference_node");
        std::filesystem::path imgs_path = package_share_directory + "/images";

        RCLCPP_INFO(this->get_logger(), "Looking for images in: %s", imgs_path.string().c_str());

        for (const auto& entry : std::filesystem::directory_iterator(imgs_path))
        {
            if (entry.path().extension() == ".jpg" || entry.path().extension() == ".png" || entry.path().extension() == ".jpeg")
            {
                std::string img_path = entry.path().string();
                cv::Mat img = cv::imread(img_path);
                if (img.empty()) {
                    RCLCPP_ERROR(this->get_logger(), "Failed to read image: %s", img_path.c_str());
                    continue;
                }
                
                std::vector<DL_RESULT> res;
                yolo_detector_->RunSession(img, res);

                for (auto& re : res)
                {
                    cv::RNG rng(cv::getTickCount());
                    cv::Scalar color(rng.uniform(0, 256), rng.uniform(0, 256), rng.uniform(0, 256));
                    cv::rectangle(img, re.box, color, 3);

                    float confidence = floor(100 * re.confidence) / 100;
                    std::string label = yolo_detector_->classes[re.classId] + " " +
                        std::to_string(confidence).substr(0, std::to_string(confidence).size() - 4);

                    cv::rectangle(
                        img,
                        cv::Point(re.box.x, re.box.y - 25),
                        cv::Point(re.box.x + label.length() * 15, re.box.y),
                        color,
                        cv::FILLED
                    );

                    cv::putText(
                        img,
                        label,
                        cv::Point(re.box.x, re.box.y - 5),
                        cv::FONT_HERSHEY_SIMPLEX,
                        0.75,
                        cv::Scalar(0, 0, 0),
                        2
                    );
                }
                cv::imshow("Result of Detection", img);
                cv::waitKey(0); // 等待按键
            }
        }
        cv::destroyAllWindows();
        RCLCPP_INFO(this->get_logger(), "Inference finished.");
    }

    int ReadCocoYaml(YOLO_V8*& p, const std::string& path) {
        std::ifstream file(path);
        if (!file.is_open())
        {
            RCLCPP_ERROR(this->get_logger(), "Failed to open file: %s", path.c_str());
            return 1;
        }

        std::string line;
        std::vector<std::string> lines;
        while (std::getline(file, line))
        {
            lines.push_back(line);
        }

        std::size_t start = 0;
        std::size_t end = 0;
        for (std::size_t i = 0; i < lines.size(); i++)
        {
            if (lines[i].find("names:") != std::string::npos)
            {
                start = i + 1;
            }
            else if (start > 0 && lines[i].find(':') != std::string::npos)
            {
                // continue
            }
            else if (start > 0)
            {
                end = i;
                break;
            }
        }
        if (end == 0) end = lines.size();


        std::vector<std::string> names;
        for (std::size_t i = start; i < end; i++)
        {
            std::stringstream ss(lines[i]);
            std::string name;
            // 提取冒号后的名字
            std::getline(ss, name, ':'); 
            std::getline(ss, name);
            // 去除名字前后的空格
            name.erase(0, name.find_first_not_of(" \t\n\r\f\v"));
            name.erase(name.find_last_not_of(" \t\n\r\f\v") + 1);
            names.push_back(name);
        }

        p->classes = names;
        return 0;
    }


private:
    YOLO_V8* yolo_detector_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<YoloNode>();
    rclcpp::shutdown();
    return 0;
}