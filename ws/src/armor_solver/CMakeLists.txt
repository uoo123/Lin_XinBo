cmake_minimum_required(VERSION 3.8)
project(armor_solver)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(more_interfaces REQUIRED) 
find_package(angles REQUIRED)

find_package(message_filters REQUIRED)
find_package(OpenCV REQUIRED) 
find_package(Eigen3 REQUIRED) 
find_package(Ceres REQUIRED)

add_executable(solver src/solver.cpp src/armor_tracker.cpp)

target_include_directories(solver PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${EIGEN3_INCLUDE_DIR}
  ${OpenCV_INCLUDE_DIRS}
  ${CERES_INCLUDE_DIRS}
)

ament_target_dependencies(solver
  rclcpp
  geometry_msgs
  sensor_msgs
  std_msgs
  tf2
  tf2_ros
  tf2_geometry_msgs
  more_interfaces
  message_filters
  cv_bridge
  angles
)

target_link_libraries(solver 
  ${OpenCV_LIBS}
  ${CERES_LIBRARIES} 
  ${tf2_ros_LIBRARIES}
  ${tf2_geometry_msgs_LIBRARIES}
)

install(TARGETS solver
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include
)



install(TARGETS solver
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
