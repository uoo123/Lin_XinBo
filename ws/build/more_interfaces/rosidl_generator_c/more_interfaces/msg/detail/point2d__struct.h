// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from more_interfaces:msg/Point2d.idl
// generated code does not contain a copyright notice

#ifndef MORE_INTERFACES__MSG__DETAIL__POINT2D__STRUCT_H_
#define MORE_INTERFACES__MSG__DETAIL__POINT2D__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"

/// Struct defined in msg/Point2d in the package more_interfaces.
typedef struct more_interfaces__msg__Point2d
{
  std_msgs__msg__Header header;
  double x;
  double y;
} more_interfaces__msg__Point2d;

// Struct for a sequence of more_interfaces__msg__Point2d.
typedef struct more_interfaces__msg__Point2d__Sequence
{
  more_interfaces__msg__Point2d * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} more_interfaces__msg__Point2d__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MORE_INTERFACES__MSG__DETAIL__POINT2D__STRUCT_H_
