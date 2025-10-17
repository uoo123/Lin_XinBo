#include "navigationClient/Navigation.hpp"
int main(int argc,char** argv) {
    rclcpp::init(argc,argv);
    auto Navigation_Client = std::make_shared<NavigationClient>("Node");
    Navigation_Client->WaitServer();
    auto goal_pose = Create_Pose_Fun("map",-0.2, 2.0, 0.0,0.0,0.0,0.0,1.0);
    Navigation_Client->SentGoal(goal_pose);
    // rclcpp::spin(Navigation_Client);
    // rclcpp::shutdown();
}