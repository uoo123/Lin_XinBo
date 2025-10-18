// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from more_interfaces:msg/Armor.idl
// generated code does not contain a copyright notice

#ifndef MORE_INTERFACES__MSG__DETAIL__ARMOR__STRUCT_H_
#define MORE_INTERFACES__MSG__DETAIL__ARMOR__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'number'
// Member 'type'
#include "rosidl_runtime_c/string.h"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.h"
// Member 'corners'
#include "more_interfaces/msg/detail/point2f__struct.h"

/// Struct defined in msg/Armor in the package more_interfaces.
typedef struct more_interfaces__msg__Armor
{
  rosidl_runtime_c__String number;
  rosidl_runtime_c__String type;
  float distance_to_image_center;
  geometry_msgs__msg__Pose pose;
  more_interfaces__msg__Point2f__Sequence corners;
} more_interfaces__msg__Armor;

// Struct for a sequence of more_interfaces__msg__Armor.
typedef struct more_interfaces__msg__Armor__Sequence
{
  more_interfaces__msg__Armor * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} more_interfaces__msg__Armor__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MORE_INTERFACES__MSG__DETAIL__ARMOR__STRUCT_H_
