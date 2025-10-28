cmake_minimum_required(VERSION 3.8)
project(yolo_inference_node)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies  -------------------------------------------------
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(ament_index_cpp REQUIRED)
find_package(OpenCV REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)


# onnxruntime -----------------------------------------------

if(NOT DEFINED ONNXRUNTIME_ROOT)
    set(ONNXRUNTIME_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/onnxruntime-linux-x64-1.23.1") 
endif()

if(NOT EXISTS "${ONNXRUNTIME_ROOT}")
    message(FATAL_ERROR "ONNX Runtime directory not found: ${ONNXRUNTIME_ROOT}. Please set ONNXRUNTIME_ROOT.")
endif()

message(STATUS "Using ONNX Runtime from: ${ONNXRUNTIME_ROOT}")


# -------------- Include Directories ------------------#
include_directories(
    "include"
    ${OpenCV_INCLUDE_DIRS}
    ${ONNXRUNTIME_ROOT}/include
)


# -------------- Add Executable and Sources ------------------#
add_executable(yolo_ros2_node src/yolo_ros2_node.cpp src/inference.cpp)
ament_target_dependencies(yolo_ros2_node rclcpp ament_index_cpp sensor_msgs cv_bridge)


# -------------- Link Libraries ------------------#
target_link_libraries(yolo_ros2_node
    ${OpenCV_LIBS}
    ${ONNXRUNTIME_ROOT}/lib/libonnxruntime.so.1.23.1
)


# -------------- Install Rules ------------------#
install(TARGETS
    yolo_ros2_node
    DESTINATION lib/${PROJECT_NAME}
)

# 安装ONNX Runtime库
install(
    FILES ${ONNXRUNTIME_ROOT}/lib/libonnxruntime.so.1.23.1
    DESTINATION lib
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE
)

# Create symbolic links in the install directory
install(CODE "
  execute_process(
    COMMAND \${CMAKE_COMMAND} -E create_symlink
    libonnxruntime.so.1.23.1 libonnxruntime.so.1
    WORKING_DIRECTORY \${CMAKE_INSTALL_PREFIX}/lib
  )
")

install(CODE "
  execute_process(
    COMMAND \${CMAKE_COMMAND} -E create_symlink
    libonnxruntime.so.1 libonnxruntime.so
    WORKING_DIRECTORY \${CMAKE_INSTALL_PREFIX}/lib
  )
")


# 安装头文件
install(
    DIRECTORY include/
    DESTINATION include
)

# 安装资源文件 (模型, yaml) 和图片
install(
    DIRECTORY resource
    DESTINATION share/${PROJECT_NAME}
)

install(
    DIRECTORY images
    DESTINATION share/${PROJECT_NAME}
)



if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()