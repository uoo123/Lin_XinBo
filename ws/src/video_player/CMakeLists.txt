cmake_minimum_required(VERSION 3.8)
project(video_player)



find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED) 

include_directories(include)

# 编译 video_player 节点
add_executable(pub src/pub.cpp)

# 链接必要的库
ament_target_dependencies(pub
  rclcpp
  sensor_msgs
  cv_bridge
)
target_link_libraries(pub ${OpenCV_LIBS})


install(TARGETS pub
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
