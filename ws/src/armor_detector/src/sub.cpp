#include <fmt/format.h>

#include <opencv2/opencv.hpp>

#include "armor_detector/armor.hpp"
#include "armor_detector/img_tools.hpp"
#include "armor_detector/detector.hpp"

#include <functional>
#include <memory>

#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Matrix3x3.h>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "cv_bridge/cv_bridge.h" 

#include "more_interfaces/msg/armors.hpp" 
#include "more_interfaces/msg/point2f.hpp"


// clang-format off
//  相机内参
static const cv::Mat camera_matrix =
    (cv::Mat_<double>(3, 3) <<  1784.83254,    0.     ,  660.04359,
                                0.        , 1803.93887,  590.84568,
                                0.        ,    0.     ,    1.);
// 畸变系数
static const cv::Mat distort_coeffs =
    (cv::Mat_<double>(1, 5) << 0.000000, 0.000000, 0.000000, 0.000000, 0.000000);
// clang-format on

static const double LIGHTBAR_LENGTH = 0.056; // 灯条长度    单位：米
static const double ARMOR_WIDTH = 0.135;     // 装甲板宽度  单位：米

static const std::vector<cv::Point3f> object_points {
    {-ARMOR_WIDTH/2,-LIGHTBAR_LENGTH/2, 0 },  // 点 1
    {ARMOR_WIDTH/2,-LIGHTBAR_LENGTH/2, 0 },  // 点 2
    {ARMOR_WIDTH/2,LIGHTBAR_LENGTH/2, 0 },  // 点 3
    {-ARMOR_WIDTH/2,LIGHTBAR_LENGTH/2, 0 }   // 点 4
};


using std::placeholders::_1;

namespace auto_aim
{
class armor_detector : public rclcpp::Node
{
public:
  armor_detector()
  : Node("armor_detector")
  {
    sub_video = this->create_subscription<sensor_msgs::msg::Image>(
      "video_player/image_raw",rclcpp::SensorDataQoS(),std::bind(&armor_detector::topic_callback,this,_1));
    det_pub = this->create_publisher<more_interfaces::msg::Armors>("/armor_detector/detections",rclcpp::SensorDataQoS());
    img_pub = this->create_publisher<sensor_msgs::msg::Image>("/armor_detector/image_result",rclcpp::SensorDataQoS());

    detector_ = std::make_unique<Detector>();
  }

private:
  void topic_callback(const sensor_msgs::msg::Image & msg) 
  {
    auto armors_msg = std::make_unique<more_interfaces::msg::Armors>();
    armors_msg->header = msg.header; 
    armors_msg->header.frame_id = msg.header.frame_id;

    cv::Mat bgr_img;
    try {
      bgr_img = cv_bridge::toCvCopy(msg, "bgr8")->image;
    } catch (const cv_bridge::Exception& e) {
      RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
      return;
    }
    
    if (bgr_img.empty()) {
        RCLCPP_WARN(this->get_logger(), "Received an empty image frame.");
        return;
    }
    std::list<Armor> armors = detector_->detect(bgr_img);

    cv::Mat draw_armor = bgr_img.clone();
    if (!armors.empty()) {
      for (const auto & armor : armors) {
        std::vector<cv::Point2f> img_points{armor.left.top,armor.right.top,armor.right.bottom,armor.left.bottom};
        cv::Mat rvec, tvec;
        cv::solvePnP(object_points,img_points,camera_matrix,distort_coeffs, rvec, tvec);

        tools::draw_points(draw_armor, armor.points);
        tools::draw_text(draw_armor, fmt::format("{},{},{:.2f}", COLORS[armor.color], ARMOR_NAMES[armor.name], armor.confidence),armor.right.bottom);
        tools::draw_text(draw_armor, fmt::format("tvec:  x{: .2f} y{: .2f} z{: .2f}", tvec.at<double>(0),tvec.at<double>(1),tvec.at<double>(2)), armor.points[2] + cv::Point2f(0, 50));
        tools::draw_text(draw_armor, fmt::format("rvec:  x{: .2f} y{: .2f} z{: .2f}", rvec.at<double>(0),rvec.at<double>(1),rvec.at<double>(2)), armor.points[2] + cv::Point2f(0, 100));
        
        more_interfaces::msg::Armor temp_armor;
        
        temp_armor.number = armor.name;
        temp_armor.type = armor.type;
        temp_armor.distance_to_image_center = cv::norm(armor.center - cv::Point2f(camera_matrix.at<double>(0, 2), camera_matrix.at<double>(1, 2)));
        temp_armor.pose.position.x = tvec.at<double>(0);
        temp_armor.pose.position.y = tvec.at<double>(1);
        temp_armor.pose.position.z = tvec.at<double>(2);

        cv::Mat rmat;
        cv::Rodrigues(rvec, rmat);
        tf2::Matrix3x3 tf2_mat(
          rmat.at<double>(0, 0), rmat.at<double>(0, 1), rmat.at<double>(0, 2),
          rmat.at<double>(1, 0), rmat.at<double>(1, 1), rmat.at<double>(1, 2),
          rmat.at<double>(2, 0), rmat.at<double>(2, 1), rmat.at<double>(2, 2)
        );

        // 2. 使用 TF2 的 getRotation 方法从旋转矩阵获取四元数
        tf2::Quaternion tf2_quat;
        tf2_mat.getRotation(tf2_quat); // 将 tf2_mat 存储的旋转转换为四元数 tf2_quat

        temp_armor.pose.orientation.x = tf2_quat.x();
        temp_armor.pose.orientation.y = tf2_quat.y();
        temp_armor.pose.orientation.z = tf2_quat.z();
        temp_armor.pose.orientation.w = tf2_quat.w();

        for (const auto& cv_point : img_points) {
            more_interfaces::msg::Point2f ros_point;
            ros_point.x = cv_point.x;
            ros_point.y = cv_point.y;
            temp_armor.corners.push_back(ros_point);
        }
        
        armors_msg->armors.push_back(temp_armor);
      }


    } else {
      RCLCPP_DEBUG(this->get_logger(), "No armors detected in frame.");
    }
    det_pub->publish(std::move(armors_msg)); 

    auto header = msg.header;
    auto processed_img_msg = cv_bridge::CvImage(header, "bgr8", draw_armor).toImageMsg();

    img_pub->publish(*processed_img_msg);
    // cv::imshow("draw_armor", draw_armor);
    // auto key = cv::waitKey(25);
  }
  rclcpp::Publisher<more_interfaces::msg::Armors>::SharedPtr det_pub;//发布角点和位姿（.->solver）
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr img_pub;//发布处理过的图像（.->plotter）

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr sub_video;

  std::unique_ptr<Detector> detector_;
};
;
}

int main(int argc,char* argv[])
{
  rclcpp::init(argc,argv);
  rclcpp::spin(std::make_shared<auto_aim::armor_detector>());
  rclcpp::shutdown();
  return 0;
}
