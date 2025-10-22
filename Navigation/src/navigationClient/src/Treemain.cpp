#include "rclcpp/rclcpp.hpp"
#include "behaviortree_cpp_v3/behavior_tree.h"
#include "behaviortree_cpp_v3/bt_factory.h"
#include "behaviortree_cpp_v3/loggers/bt_zmq_publisher.h"
#include "navigationClient/TreeAction.hpp"
#include "behaviortree_cpp_v3/xml_parsing.h"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    rclcpp::Rate(50);
    auto executor = std::make_shared<rclcpp::executors::MultiThreadedExecutor>();

    auto node = rclcpp::Node::make_shared("bt_navigation_node");
    BT::Blackboard::Ptr bb = BT::Blackboard::create();
    bb->set<rclcpp::Node::SharedPtr>("RosNode",node);
    executor->add_node(node);
    std::thread spin_thread([executor]() {
        executor->spin();
    });

    node->declare_parameter<std::string>("bt_xml_file", "src/navigationClient/BehaviorTrees/NavTree.xml");
    std::string bt_xml_file;
    node->get_parameter("bt_xml_file", bt_xml_file);

    RCLCPP_INFO(node->get_logger(), "行为树文件路径: %s", bt_xml_file.c_str());
    
    if (!fs::exists(bt_xml_file)) {
        RCLCPP_ERROR(node->get_logger(), "行为树文件不存在: %s", bt_xml_file.c_str());
        return 1;
    }

    BT::BehaviorTreeFactory factory;

    factory.registerNodeType<NavigateToPose>("NavigateToPose");
    factory.registerNodeType<WaitForSeconds>("WaitForSeconds");
    factory.registerNodeType<BT::RetryNode>("RetryNode");

    RCLCPP_INFO(node->get_logger(), "从文件加载行为树: %s", bt_xml_file.c_str());
    auto tree = factory.createTreeFromFile(bt_xml_file,bb);
    RCLCPP_INFO(node->get_logger(), "行为树加载完成");

    auto pos1 = Create_Pose_Fun("map", -0.2, 2.0, 0.0);
    auto pos2 = Create_Pose_Fun("map", 0, -2.0, 0.0);

    tree.rootBlackboard()->set("pos1",pos1);
    tree.rootBlackboard()->set("pos2",pos2);

    // std::string model_xml = BT::writeTreeNodesModelXML(factory);
    // std::ofstream model_file("nodes_model.xml");
    // model_file << model_xml;
    // model_file.close();

    BT::PublisherZMQ publisher_zmq(tree,5555);

    RCLCPP_INFO(node->get_logger(), "开始执行循环导航");
    try {
        auto status = tree.tickRootWhileRunning();
        RCLCPP_INFO(node->get_logger(), "行为树执行完成，状态: %s", 
                    BT::toStr(status).c_str());
    } catch (const std::exception& e) {
        RCLCPP_ERROR(node->get_logger(), "行为树执行异常: %s", e.what());
    }
    
    rclcpp::shutdown();
    return 0;
}