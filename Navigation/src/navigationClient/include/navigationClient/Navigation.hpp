#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include <geometry_msgs/msg/pose_stamped.hpp>


using NavagationToPos = nav2_msgs::action::NavigateToPose;
using GoalHandleNavigateToPose = rclcpp_action::ClientGoalHandle<nav2_msgs::action::NavigateToPose>;
using std::placeholders::_1;
using std::placeholders::_2;
using NavigationFeedbackCallback = std::function<void(std::shared_ptr<const NavagationToPos::Feedback>)>;
using NavigationResponseCallback = std::function<void(GoalHandleNavigateToPose::SharedPtr)>;
using NavigationResultCallback = std::function<void(const GoalHandleNavigateToPose::WrappedResult&)>;

class NavigationClient{

public:
    NavigationClient(rclcpp::Node::SharedPtr fNode) : NavNode(fNode) {
        this->Client_ptr = rclcpp_action::create_client<NavagationToPos>(NavNode,"navigate_to_pose");
        RCLCPP_INFO(NavNode->get_logger(),"Navigation Client Started.");
    }

    void WaitServer();

    void SentGoal(geometry_msgs::msg::PoseStamped & pose);
    int success_finish;
    
    bool succ_sent;
    NavigationResponseCallback ResponseCallbackFunction;
    NavigationFeedbackCallback FeedbackFunction;
    NavigationResultCallback ResultCallbackFunction;
    rclcpp::Node::SharedPtr NavNode;
    GoalHandleNavigateToPose::SharedPtr current_goal_handle_;
private:
    rclcpp_action::Client<NavagationToPos>::SharedPtr Client_ptr;
    std::shared_ptr<GoalHandleNavigateToPose> GoalHandle;
    

    void Feedback_Callback(GoalHandleNavigateToPose::SharedPtr,std::shared_ptr<const NavagationToPos::Feedback> feedback);
    void Goal_Response_Callback(GoalHandleNavigateToPose::SharedPtr future);
    void Result_Callback(const GoalHandleNavigateToPose::WrappedResult & Result);
    
    

};


geometry_msgs::msg::PoseStamped Create_Pose_Fun(const std::string & frame_id,double x, double y, double z,double qx = 0.0, double qy = 0.0, double qz = 0.0, double qw = 1.0);