cmake_minimum_required(VERSION 3.8)
project(more_interfaces)

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(builtin_interfaces REQUIRED)
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Armors.msg"
  "msg/Armor.msg"
  "msg/Target.msg"
  "msg/Point2f.msg"
  "msg/Point2d.msg"
  DEPENDENCIES geometry_msgs std_msgs builtin_interfaces# Add packages that above messages depend on, in this case geometry_msgs for Sphere.msg
)

ament_package()
