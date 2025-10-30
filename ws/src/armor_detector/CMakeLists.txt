cmake_minimum_required(VERSION 3.8)
project(armor_detector)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED) 
find_package(fmt REQUIRED) 
find_package(more_interfaces REQUIRED) 
find_package(tf2 REQUIRED)

set(ONNXRUNTIME_INCLUDE_DIR "/usr/local/onnxruntime/include/include") 
set(ONNXRUNTIME_LIBRARY "/usr/local/onnxruntime/lib/libonnxruntime.so") 


install(DIRECTORY include/
  DESTINATION include
)


add_executable(detector 
  src/sub.cpp
  src/detector.cpp 
)

target_include_directories(detector PRIVATE 
    include
    ${ONNXRUNTIME_INCLUDE_DIR}
)

ament_target_dependencies(detector
  rclcpp
  sensor_msgs
  cv_bridge
  more_interfaces 
  tf2
)

target_link_libraries(detector 
    ${OpenCV_LIBS} 
    fmt::fmt
    ${ONNXRUNTIME_LIBRARY}
)

install(TARGETS detector
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()