#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "time.h"
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include <geometry_msgs/msg/pose_stamped.hpp>
#include "navigationClient/Navigation.hpp"
using NavagationToPos = nav2_msgs::action::NavigateToPose;
using GoalHandleNavigateToPose = rclcpp_action::ClientGoalHandle<nav2_msgs::action::NavigateToPose>;
using std::placeholders::_1;
using std::placeholders::_2;



void NavigationClient::WaitServer() {
    while (!this->Client_ptr->wait_for_action_server(std::chrono::seconds(1))) {
        if (!rclcpp::ok()) {
            RCLCPP_ERROR(NavNode->get_logger(), "Stopped");
            return;
        }
        RCLCPP_INFO(NavNode->get_logger(), "Wait NavigateToPose Action Server");
    }
    RCLCPP_INFO(NavNode->get_logger(), "Connected");
}

void NavigationClient::SentGoal(geometry_msgs::msg::PoseStamped & pose) {
    succ_sent = 0;
    auto GoalMsg = NavagationToPos::Goal();
    success_finish = 0;
    GoalMsg.pose = pose;
    RCLCPP_INFO(NavNode->get_logger(),"NavClient发送导航信息...");

    auto SendGoalOptions = rclcpp_action::Client<NavagationToPos>::SendGoalOptions();
    SendGoalOptions.feedback_callback = std::bind(&NavigationClient::Feedback_Callback,this,_1,_2);
    SendGoalOptions.goal_response_callback = std::bind(&NavigationClient::Goal_Response_Callback,this,_1);
    SendGoalOptions.result_callback = std::bind(&NavigationClient::Result_Callback,this,_1);
    this->Client_ptr->async_send_goal(GoalMsg, SendGoalOptions);

    RCLCPP_INFO(NavNode->get_logger(),"Finished publish");
}

void Default_FeedBack_Callback(std::shared_ptr<const NavagationToPos::Feedback> feedback,rclcpp::Node::SharedPtr NavNode) {
    auto CurrentPose = feedback->current_pose;
    RCLCPP_INFO(NavNode->get_logger(),"Distance Remaining:%.4f Now position:(%.1f,%.1f,%.1f) , (w,x,y,z):(%.1f,%.1f,%.1f,%.1f)",
    feedback->distance_remaining,
    CurrentPose.pose.position.x,CurrentPose.pose.position.y,CurrentPose.pose.position.z,
    CurrentPose.pose.orientation.w,CurrentPose.pose.orientation.x,CurrentPose.pose.orientation.y,CurrentPose.pose.orientation.z);
}

void NavigationClient::Feedback_Callback(GoalHandleNavigateToPose::SharedPtr,std::shared_ptr<const NavagationToPos::Feedback> feedback) {
    if(FeedbackFunction) 
        FeedbackFunction(feedback);
    else 
        Default_FeedBack_Callback(feedback,NavNode);
}


void Default_Response_Callback(GoalHandleNavigateToPose::SharedPtr future,NavigationClient* NavC) {
    if(!NavC) throw std::runtime_error("NavClient is nullptr!");
    NavC->current_goal_handle_ = future;
    if(!future) RCLCPP_INFO(NavC->NavNode->get_logger(),"Rejected");
    else {
        RCLCPP_INFO(NavC->NavNode->get_logger(),"Accepted");
        NavC->succ_sent = 1;
    }
}
void NavigationClient::Goal_Response_Callback(GoalHandleNavigateToPose::SharedPtr future) {
    if(ResponseCallbackFunction) 
        ResponseCallbackFunction(future);
    else
        Default_Response_Callback(future,this);
}


void Default_Result_Callback(const GoalHandleNavigateToPose::WrappedResult & Result,NavigationClient* NavC) {
    if(!NavC) throw std::runtime_error("NavClient is nullptr!");
    switch (Result.code) {
        case rclcpp_action::ResultCode::SUCCEEDED:
            RCLCPP_INFO(NavC->NavNode->get_logger(), "导航成功完成");
            NavC->success_finish = 1;
            break;
        case rclcpp_action::ResultCode::ABORTED:
            RCLCPP_ERROR(NavC->NavNode->get_logger(), "导航被中止");
            NavC->success_finish = -1;
            break;
        case rclcpp_action::ResultCode::CANCELED:
            RCLCPP_WARN(NavC->NavNode->get_logger(), "导航被取消");
            NavC->success_finish = -1;
            break;
        default:
            RCLCPP_ERROR(NavC->NavNode->get_logger(), "未知结果");
            NavC->success_finish = -1;
            break;
    }
    NavC->current_goal_handle_.reset();
}
void NavigationClient::Result_Callback(const GoalHandleNavigateToPose::WrappedResult & Result) {
    if(ResultCallbackFunction) 
        ResultCallbackFunction(Result);
    else
        Default_Result_Callback(Result,this);
}

geometry_msgs::msg::PoseStamped Create_Pose_Fun(const std::string & frame_id,double x, double y, double z, double qx, double qy, double qz, double qw) {
    geometry_msgs::msg::PoseStamped goal_pose;
    goal_pose.header.frame_id = frame_id;
    goal_pose.header.stamp = rclcpp::Clock().now();
    
    goal_pose.pose.position.x = x;
    goal_pose.pose.position.y = y;
    goal_pose.pose.position.z = z;
    
    goal_pose.pose.orientation.x = qx;
    goal_pose.pose.orientation.y = qy;
    goal_pose.pose.orientation.z = qz;
    goal_pose.pose.orientation.w = qw;
    
    return goal_pose;
}