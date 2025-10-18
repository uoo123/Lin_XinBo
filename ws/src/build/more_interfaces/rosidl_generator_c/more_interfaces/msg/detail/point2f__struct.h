// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from more_interfaces:msg/Point2f.idl
// generated code does not contain a copyright notice

#ifndef MORE_INTERFACES__MSG__DETAIL__POINT2F__STRUCT_H_
#define MORE_INTERFACES__MSG__DETAIL__POINT2F__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in msg/Point2f in the package more_interfaces.
typedef struct more_interfaces__msg__Point2f
{
  float x;
  float y;
} more_interfaces__msg__Point2f;

// Struct for a sequence of more_interfaces__msg__Point2f.
typedef struct more_interfaces__msg__Point2f__Sequence
{
  more_interfaces__msg__Point2f * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} more_interfaces__msg__Point2f__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MORE_INTERFACES__MSG__DETAIL__POINT2F__STRUCT_H_
