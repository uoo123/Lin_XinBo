#include <chrono>
#include <memory>
#include <opencv2/opencv.hpp>

#include "rclcpp/rclcpp.hpp"
#include "cv_bridge/cv_bridge.h" 
#include "sensor_msgs/msg/image.hpp" 

using namespace std::chrono_literals;

class video_player : public rclcpp::Node
{
public:
  video_player()
  : Node("video_player")
  {
    this->declare_parameter<std::string>("video_path");

    std::string video_path;
    if (this->get_parameter("video_path", video_path) && !video_path.empty())
    {
        RCLCPP_INFO(this->get_logger(), "Loading video from path: %s", video_path.c_str());
    }
    else
    {
        RCLCPP_ERROR(this->get_logger(), 
            "Video path parameter 'video_path' not found or is empty! Cannot start video player.");
        return; 
    }
    cap_.open(video_path); 
    publisher_ = this->create_publisher<sensor_msgs::msg::Image>("video_player/image_raw",rclcpp::SensorDataQoS());
    timer_ = this->create_wall_timer(
      33.3ms,std::bind(&video_player::publishFrame,this));
  }
private:

  void publishFrame()
  {
    cv::Mat frame;
    cap_ >> frame;

    if (frame.empty()) {
        RCLCPP_WARN(this->get_logger(), "Video end or failed to read frame.");
        rclcpp::shutdown();
        return; 
    }

    std_msgs::msg::Header header;
    header.stamp = this->now(); // 设置时间戳
    header.frame_id = "camera_optical_frame";
    
    auto cv_ptr = cv_bridge::CvImage(header, "bgr8", frame);
    
    publisher_->publish(*cv_ptr.toImageMsg());
  }
  rclcpp::TimerBase::SharedPtr timer_;
  cv::VideoCapture cap_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
};

int main(int argc,char* argv[])
{
  rclcpp::init(argc,argv);
  rclcpp::spin(std::make_shared<video_player>());
  rclcpp::shutdown();
  return 0;
}
