cmake_minimum_required(VERSION 3.8)
project(navigationClient)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(nav2_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(behaviortree_cpp_v3 REQUIRED)
find_package(PkgConfig REQUIRED)

# add_executable(Navigation src/NavigationClientmain.cpp src/NavigationClient.cpp)
add_executable(Treemain src/Treemain.cpp src/NavigationClient.cpp src/TreesNode.cpp)

target_include_directories(Treemain PUBLIC   
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

# target_include_directories(Navigation PUBLIC   
#   $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
#   $<INSTALL_INTERFACE:include>)


# ament_target_dependencies(Navigation
#   rclcpp
#   rclcpp_action
#   nav2_msgs
#   geometry_msgs
#   behaviortree_cpp_v3
# )
ament_target_dependencies(Treemain
  rclcpp
  rclcpp_action
  nav2_msgs
  geometry_msgs
  behaviortree_cpp_v3
)

install(
  TARGETS  Treemain
  DESTINATION lib/${PROJECT_NAME}
)
install(DIRECTORY BehaviorTrees/
  DESTINATION share/${PROJECT_NAME}/BehaviorTrees)
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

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
