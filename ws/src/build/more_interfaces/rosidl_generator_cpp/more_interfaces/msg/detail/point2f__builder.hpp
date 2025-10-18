// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from more_interfaces:msg/Point2f.idl
// generated code does not contain a copyright notice

#ifndef MORE_INTERFACES__MSG__DETAIL__POINT2F__BUILDER_HPP_
#define MORE_INTERFACES__MSG__DETAIL__POINT2F__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "more_interfaces/msg/detail/point2f__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace more_interfaces
{

namespace msg
{

namespace builder
{

class Init_Point2f_y
{
public:
  explicit Init_Point2f_y(::more_interfaces::msg::Point2f & msg)
  : msg_(msg)
  {}
  ::more_interfaces::msg::Point2f y(::more_interfaces::msg::Point2f::_y_type arg)
  {
    msg_.y = std::move(arg);
    return std::move(msg_);
  }

private:
  ::more_interfaces::msg::Point2f msg_;
};

class Init_Point2f_x
{
public:
  Init_Point2f_x()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Point2f_y x(::more_interfaces::msg::Point2f::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_Point2f_y(msg_);
  }

private:
  ::more_interfaces::msg::Point2f msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::more_interfaces::msg::Point2f>()
{
  return more_interfaces::msg::builder::Init_Point2f_x();
}

}  // namespace more_interfaces

#endif  // MORE_INTERFACES__MSG__DETAIL__POINT2F__BUILDER_HPP_
