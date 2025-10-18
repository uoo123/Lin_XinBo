#include <functional>
#include <memory>

#include <opencv2/opencv.hpp>
#include "cv_bridge/cv_bridge.h"

#include "message_filters/subscriber.h"
#include "message_filters/synchronizer.h"
#include "message_filters/sync_policies/approximate_time.h"

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "more_interfaces/msg/point2d.hpp"


using std::placeholders::_1;
using std::placeholders::_2; 


using ImageMsg = sensor_msgs::msg::Image;
using PointMsg = more_interfaces::msg::Point2d;
using SyncPolicy = message_filters::sync_policies::ApproximateTime<ImageMsg, PointMsg>;
using Synchronizer = message_filters::Synchronizer<SyncPolicy>;


class plotter : public rclcpp::Node
{
public:
  plotter()
  : Node("plotter")
  {
    auto qos_profile = rclcpp::SensorDataQoS().get_rmw_qos_profile();
    img_sub_ = std::make_shared<message_filters::Subscriber<ImageMsg>>(
        this, "/armor_detector/image_result", qos_profile); 
    point_sub_ = std::make_shared<message_filters::Subscriber<PointMsg>>(
        this, "armor_solver/target", qos_profile);
    sync_ = std::make_shared<Synchronizer>(SyncPolicy(100), *img_sub_, *point_sub_);
    sync_->registerCallback(
        std::bind(&plotter::topic_callback, this, _1, _2));
  }

private:
  void topic_callback(const ImageMsg::ConstSharedPtr& img_msg, 
      const PointMsg::ConstSharedPtr& point_msg)
  {
    cv::Mat bgr_img;
    try {
      bgr_img = cv_bridge::toCvCopy(img_msg, "bgr8")->image;
    } catch (const cv_bridge::Exception& e) {
      RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
      return;
    }
    if (bgr_img.empty()) {
        RCLCPP_WARN(this->get_logger(), "Received an empty image frame.");
        return;
    }
    cv::Mat img = bgr_img.clone();
    //pred points
    cv::Point2d image_points(point_msg->x, point_msg->y);
    // RCLCPP_INFO(this->get_logger(), "circle(%.2f, %.2f)",image_points.x,image_points.y);
    // RCLCPP_INFO(this->get_logger(), "img(%d, %d)",img.cols,img.rows);
    cv::circle(img, image_points, 15, cv::Scalar(255, 0, 0), -1);
    cv::imshow("Plotter Output", img);
    cv::waitKey(10); 

  }
  std::shared_ptr<message_filters::Subscriber<ImageMsg>> img_sub_;
  std::shared_ptr<message_filters::Subscriber<PointMsg>> point_sub_;

  std::shared_ptr<Synchronizer> sync_; 

};

int main(int argc,char * argv[])
{
  rclcpp::init(argc,argv);
  rclcpp::spin(std::make_shared<plotter>());
  rclcpp::shutdown();
  return 0;
}