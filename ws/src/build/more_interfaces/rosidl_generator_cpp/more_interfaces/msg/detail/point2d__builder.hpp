// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from more_interfaces:msg/Point2d.idl
// generated code does not contain a copyright notice

#ifndef MORE_INTERFACES__MSG__DETAIL__POINT2D__BUILDER_HPP_
#define MORE_INTERFACES__MSG__DETAIL__POINT2D__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "more_interfaces/msg/detail/point2d__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace more_interfaces
{

namespace msg
{

namespace builder
{

class Init_Point2d_y
{
public:
  explicit Init_Point2d_y(::more_interfaces::msg::Point2d & msg)
  : msg_(msg)
  {}
  ::more_interfaces::msg::Point2d y(::more_interfaces::msg::Point2d::_y_type arg)
  {
    msg_.y = std::move(arg);
    return std::move(msg_);
  }

private:
  ::more_interfaces::msg::Point2d msg_;
};

class Init_Point2d_x
{
public:
  explicit Init_Point2d_x(::more_interfaces::msg::Point2d & msg)
  : msg_(msg)
  {}
  Init_Point2d_y x(::more_interfaces::msg::Point2d::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_Point2d_y(msg_);
  }

private:
  ::more_interfaces::msg::Point2d msg_;
};

class Init_Point2d_header
{
public:
  Init_Point2d_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Point2d_x header(::more_interfaces::msg::Point2d::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_Point2d_x(msg_);
  }

private:
  ::more_interfaces::msg::Point2d msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::more_interfaces::msg::Point2d>()
{
  return more_interfaces::msg::builder::Init_Point2d_header();
}

}  // namespace more_interfaces

#endif  // MORE_INTERFACES__MSG__DETAIL__POINT2D__BUILDER_HPP_
