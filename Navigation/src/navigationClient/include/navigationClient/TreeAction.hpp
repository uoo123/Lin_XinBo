#include "behaviortree_cpp_v3/action_node.h"
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "nav2_msgs/action/navigate_to_pose.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "navigationClient/Navigation.hpp"
#include "chrono"
using namespace std::chrono;

using GoalFinishCallback = std::function<void(bool)>;
class NavigateToPose : public BT::StatefulActionNode{

public:
    NavigateToPose(const std::string& name, const BT::NodeConfiguration& config);

    static BT::PortsList providedPorts() {
        return {
            BT::InputPort<geometry_msgs::msg::PoseStamped>("target_pose", "目标位置"),
            BT::OutputPort<bool>("success", "导航是否成功")
        };
    }
    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;
    std::thread thr;
    rclcpp::Node::SharedPtr Node;
    std::shared_ptr<NavigationClient> NavClient;
    
    rclcpp::executors::SingleThreadedExecutor::SharedPtr executor_;
    std::thread spin_thread_;
};



class WaitForSeconds : public BT::StatefulActionNode
{
public:

    WaitForSeconds(const std::string& name, const BT::NodeConfiguration& config)
        : StatefulActionNode(name, config), duration_(rclcpp::Duration(1s)) {}

    static BT::PortsList providedPorts();

    BT::NodeStatus onStart() override;

    BT::NodeStatus onRunning() override;

    void onHalted() override;


private:
    rclcpp::Time start_time_;
    rclcpp::Duration duration_;
};