cmake_minimum_required(VERSION 3.8)
project(plotter)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(more_interfaces REQUIRED)
find_package(OpenCV REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(message_filters REQUIRED)

ament_export_dependencies(
  rclcpp
  sensor_msgs
  more_interfaces
  OpenCV
  cv_bridge
  message_filters
)

add_executable(plotter src/plotter.cpp)

ament_target_dependencies(plotter
  rclcpp
  sensor_msgs
  more_interfaces
  OpenCV
  cv_bridge
  message_filters
)

install(TARGETS
  plotter
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
