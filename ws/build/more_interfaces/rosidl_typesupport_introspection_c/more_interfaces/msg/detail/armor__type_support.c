// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from more_interfaces:msg/Armor.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "more_interfaces/msg/detail/armor__rosidl_typesupport_introspection_c.h"
#include "more_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "more_interfaces/msg/detail/armor__functions.h"
#include "more_interfaces/msg/detail/armor__struct.h"


// Include directives for member types
// Member `number`
// Member `type`
#include "rosidl_runtime_c/string_functions.h"
// Member `pose`
#include "geometry_msgs/msg/pose.h"
// Member `pose`
#include "geometry_msgs/msg/detail/pose__rosidl_typesupport_introspection_c.h"
// Member `corners`
#include "more_interfaces/msg/point2f.h"
// Member `corners`
#include "more_interfaces/msg/detail/point2f__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  more_interfaces__msg__Armor__init(message_memory);
}

void more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_fini_function(void * message_memory)
{
  more_interfaces__msg__Armor__fini(message_memory);
}

size_t more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__size_function__Armor__corners(
  const void * untyped_member)
{
  const more_interfaces__msg__Point2f__Sequence * member =
    (const more_interfaces__msg__Point2f__Sequence *)(untyped_member);
  return member->size;
}

const void * more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__get_const_function__Armor__corners(
  const void * untyped_member, size_t index)
{
  const more_interfaces__msg__Point2f__Sequence * member =
    (const more_interfaces__msg__Point2f__Sequence *)(untyped_member);
  return &member->data[index];
}

void * more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__get_function__Armor__corners(
  void * untyped_member, size_t index)
{
  more_interfaces__msg__Point2f__Sequence * member =
    (more_interfaces__msg__Point2f__Sequence *)(untyped_member);
  return &member->data[index];
}

void more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__fetch_function__Armor__corners(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const more_interfaces__msg__Point2f * item =
    ((const more_interfaces__msg__Point2f *)
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__get_const_function__Armor__corners(untyped_member, index));
  more_interfaces__msg__Point2f * value =
    (more_interfaces__msg__Point2f *)(untyped_value);
  *value = *item;
}

void more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__assign_function__Armor__corners(
  void * untyped_member, size_t index, const void * untyped_value)
{
  more_interfaces__msg__Point2f * item =
    ((more_interfaces__msg__Point2f *)
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__get_function__Armor__corners(untyped_member, index));
  const more_interfaces__msg__Point2f * value =
    (const more_interfaces__msg__Point2f *)(untyped_value);
  *item = *value;
}

bool more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__resize_function__Armor__corners(
  void * untyped_member, size_t size)
{
  more_interfaces__msg__Point2f__Sequence * member =
    (more_interfaces__msg__Point2f__Sequence *)(untyped_member);
  more_interfaces__msg__Point2f__Sequence__fini(member);
  return more_interfaces__msg__Point2f__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_member_array[5] = {
  {
    "number",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(more_interfaces__msg__Armor, number),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(more_interfaces__msg__Armor, type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "distance_to_image_center",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(more_interfaces__msg__Armor, distance_to_image_center),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "pose",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(more_interfaces__msg__Armor, pose),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "corners",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(more_interfaces__msg__Armor, corners),  // bytes offset in struct
    NULL,  // default value
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__size_function__Armor__corners,  // size() function pointer
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__get_const_function__Armor__corners,  // get_const(index) function pointer
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__get_function__Armor__corners,  // get(index) function pointer
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__fetch_function__Armor__corners,  // fetch(index, &value) function pointer
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__assign_function__Armor__corners,  // assign(index, value) function pointer
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__resize_function__Armor__corners  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_members = {
  "more_interfaces__msg",  // message namespace
  "Armor",  // message name
  5,  // number of fields
  sizeof(more_interfaces__msg__Armor),
  more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_member_array,  // message members
  more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_init_function,  // function to initialize message memory (memory has to be allocated)
  more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_type_support_handle = {
  0,
  &more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_more_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, more_interfaces, msg, Armor)() {
  more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, geometry_msgs, msg, Pose)();
  more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_member_array[4].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, more_interfaces, msg, Point2f)();
  if (!more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_type_support_handle.typesupport_identifier) {
    more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &more_interfaces__msg__Armor__rosidl_typesupport_introspection_c__Armor_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
