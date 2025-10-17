#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "time.h"
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include <geometry_msgs/msg/pose_stamped.hpp>

using GoalFinishCallback = std::function<void(bool)>;
using NavagationToPos = nav2_msgs::action::NavigateToPose;
using GoalHandleNavigateToPose = rclcpp_action::ClientGoalHandle<nav2_msgs::action::NavigateToPose>;
using std::placeholders::_1;
using std::placeholders::_2;

class NavigationClient : public rclcpp::Node{

public:
    NavigationClient(const std::string name) : Node(name) {
        this->Client_ptr = rclcpp_action::create_client<NavagationToPos>(this,"navigate_to_pose");
        RCLCPP_INFO(this->get_logger(),"Client Started.");
    }

    void WaitServer();

    void SentGoal(geometry_msgs::msg::PoseStamped & pose);
    void setGoalFinishCallback(GoalFinishCallback callback);
    int success_finish;
    geometry_msgs::msg::PoseStamped Feedback;
    
    bool succ_sent;
    
private:
    GoalFinishCallback goal_finish_callback_;
    rclcpp_action::Client<NavagationToPos>::SharedPtr Client_ptr;
    std::shared_ptr<GoalHandleNavigateToPose> GoalHandle;
    GoalHandleNavigateToPose::SharedPtr current_goal_handle_;

    void Feedback_Callback(GoalHandleNavigateToPose::SharedPtr,std::shared_ptr<const NavagationToPos::Feedback> feedback);
    void Goal_Response_Callback(GoalHandleNavigateToPose::SharedPtr future);
    void Result_Callback(const GoalHandleNavigateToPose::WrappedResult & Result);

    

};


geometry_msgs::msg::PoseStamped Create_Pose_Fun(const std::string & frame_id,double x, double y, double z,double qx = 0.0, double qy = 0.0, double qz = 0.0, double qw = 1.0);