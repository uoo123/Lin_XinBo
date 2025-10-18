#include "navigationClient/TreeAction.hpp"
#include "behaviortree_cpp_v3/bt_factory.h"
#include "rclcpp/rclcpp.hpp"
#include <chrono>
#include <thread>
#include <atomic>
#include <memory>

NavigateToPose::NavigateToPose(const std::string& name, const BT::NodeConfiguration& config) : BT::StatefulActionNode(name, config) {
    Node = rclcpp::Node::make_shared("navigate_to_pose");
    NavClient = std::make_shared<NavigationClient>("NavClient");
}

BT::NodeStatus NavigateToPose::onStart() {
    NavClient->WaitServer();
    geometry_msgs::msg::PoseStamped target_pose;
    if(!getInput("target_pose",target_pose)) {
        RCLCPP_ERROR(Node->get_logger(),"没有target_pose信息");
        return BT::NodeStatus::FAILURE;
    }
    RCLCPP_INFO(Node->get_logger(),"准备发送target信息");
    NavClient->SentGoal(target_pose);
    for(int i=1;i<=50000;i++)
        rclcpp::spin_some(NavClient);
    if(NavClient->succ_sent == 0) return BT::NodeStatus::FAILURE;
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus NavigateToPose::onRunning() {
    for(int i=1;i<=1000;i++)
        rclcpp::spin_some(NavClient);

    switch (NavClient->success_finish) {
        case -1:
            RCLCPP_ERROR(Node->get_logger(),"导航未能结束");
            return BT::NodeStatus::FAILURE;
        case 0:
            return BT::NodeStatus::RUNNING;
        case 1:
            RCLCPP_INFO(Node->get_logger(),"导航成功结束");
            return BT::NodeStatus::SUCCESS;
        default:
            RCLCPP_INFO(Node->get_logger(),"未知问题");
            return BT::NodeStatus::FAILURE;
    }
}

void NavigateToPose::onHalted() {thr.join();}

BT::PortsList WaitForSeconds::providedPorts() {
    return { BT::InputPort<double>("seconds") };
}

BT::NodeStatus WaitForSeconds::onStart() {
    double wait_time = 0.0;
    if (!getInput<double>("seconds", wait_time)) {
        wait_time = 5.0;
    }

    duration_ = rclcpp::Duration::from_seconds(wait_time);
    start_time_ = rclcpp::Clock().now();
        
    auto node = rclcpp::Node::make_shared("wait_node");
    RCLCPP_INFO(node->get_logger(), "开始等待 %.1f 秒", wait_time);
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus WaitForSeconds::onRunning() {
    auto current_time = rclcpp::Clock().now();
    auto elapsed = current_time - start_time_;
        
    if (elapsed >= duration_)
    {
        auto node = rclcpp::Node::make_shared("wait_node");
        RCLCPP_INFO(node->get_logger(), "等待完成");
            return BT::NodeStatus::SUCCESS;
    }
        
    return BT::NodeStatus::RUNNING;
}

void WaitForSeconds::onHalted() {
    auto node = rclcpp::Node::make_shared("wait_node");
    RCLCPP_INFO(node->get_logger(), "等待被中断");
}

BT_REGISTER_NODES(factory) {
  factory.registerNodeType<NavigateToPose>("NavigateToPose");
  factory.registerNodeType<WaitForSeconds>("WaitForSeconds");
}