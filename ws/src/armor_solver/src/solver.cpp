#include <opencv2/opencv.hpp>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "cv_bridge/cv_bridge.h" 

#include "std_msgs/msg/header.hpp" 
#include "geometry_msgs/msg/pose_stamped.hpp"  
#include "more_interfaces/msg/armors.hpp" 
#include "more_interfaces/msg/target.hpp" 
#include "more_interfaces/msg/point2d.hpp"

#include <tf2_ros/buffer.h> 
#include <tf2_ros/transform_listener.h> 
#include <tf2_ros/message_filter.h>
#include <tf2_ros/create_timer_ros.h> 
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <message_filters/subscriber.h> 

#include <memory>
#include <vector>
#include <functional>
#include <fmt/format.h>
#include <chrono>

#include "armor_solver/motion_model.hpp"
#include "armor_solver/armor_tracker.hpp"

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

using std::placeholders::_1;
namespace auto_aim
{
class solver : public rclcpp::Node
{
public:
  solver()
  : Node("solver")
  {
    // Tracker
    RCLCPP_DEBUG(this->get_logger(), "we get started");

    double max_match_distance = this->declare_parameter<double>("tracker.max_match_distance");
    double max_match_yaw_diff = this->declare_parameter<double>("tracker.max_match_yaw_diff");
    tracker_ = std::make_unique<Tracker>(this->get_logger(),max_match_distance, max_match_yaw_diff);
    tracker_->tracking_thres = this->declare_parameter<double>("tracker.tracking_thres");
    lost_time_thres_ = this->declare_parameter<double>("tracker.lost_time_thres");

    // EKF
    // xa = x_armor, xc = x_robot_center
    // state: xc, v_xc, yc, v_yc, zc, v_zc, yaw, v_yaw, r, d_zc
    // measurement: p, y, d, yaw
    // f - Process function
    auto f = Predict(0.005);
    // h - Observation function
    auto h = Measure();
    // update_Q - process noise covariance matrix
    s2qx_ = declare_parameter<double>("ekf.sigma2_q_x");
    s2qy_ = declare_parameter<double>("ekf.sigma2_q_y");
    s2qz_ = declare_parameter<double>("ekf.sigma2_q_z");
    s2qyaw_ = declare_parameter<double>("ekf.sigma2_q_yaw");
    s2qr_ = declare_parameter<double>("ekf.sigma2_q_r");
    s2qd_zc_ = declare_parameter<double>("ekf.sigma2_q_d_zc");

    auto u_q = [this]() {
      Eigen::Matrix<double, X_N, X_N> q;
      double t = dt_, x = s2qx_, y = s2qy_, z = s2qz_, yaw = s2qyaw_, r = s2qr_, d_zc=s2qd_zc_;
      double q_x_x = pow(t, 4) / 4 * x, q_x_vx = pow(t, 3) / 2 * x, q_vx_vx = pow(t, 2) * x;
      double q_y_y = pow(t, 4) / 4 * y, q_y_vy = pow(t, 3) / 2 * y, q_vy_vy = pow(t, 2) * y;
      double q_z_z = pow(t, 4) / 4 * x, q_z_vz = pow(t, 3) / 2 * x, q_vz_vz = pow(t, 2) * z;
      double q_yaw_yaw = pow(t, 4) / 4 * yaw, q_yaw_vyaw = pow(t, 3) / 2 * yaw,
            q_vyaw_vyaw = pow(t, 2) * yaw;
      double q_r = pow(t, 4) / 4 * r;
      double q_d_zc = pow(t, 4) / 4 * d_zc;
      // clang-format off
      //    xc      v_xc    yc      v_yc    zc      v_zc    yaw         v_yaw       r       d_za
      q <<  q_x_x,  q_x_vx, 0,      0,      0,      0,      0,          0,          0,      0,
            q_x_vx, q_vx_vx,0,      0,      0,      0,      0,          0,          0,      0,
            0,      0,      q_y_y,  q_y_vy, 0,      0,      0,          0,          0,      0,
            0,      0,      q_y_vy, q_vy_vy,0,      0,      0,          0,          0,      0,
            0,      0,      0,      0,      q_z_z,  q_z_vz, 0,          0,          0,      0,
            0,      0,      0,      0,      q_z_vz, q_vz_vz,0,          0,          0,      0,
            0,      0,      0,      0,      0,      0,      q_yaw_yaw,  q_yaw_vyaw, 0,      0,
            0,      0,      0,      0,      0,      0,      q_yaw_vyaw, q_vyaw_vyaw,0,      0,
            0,      0,      0,      0,      0,      0,      0,          0,          q_r,    0,
            0,      0,      0,      0,      0,      0,      0,          0,          0,      q_d_zc;

      // clang-format on
      return q;
    };
    // update_R - measurement noise covariance matrix
    r_x_ = declare_parameter<double>("ekf.r_x");
    r_y_ = declare_parameter<double>("ekf.r_y");
    r_z_ = declare_parameter<double>("ekf.r_z");
    r_yaw_ = declare_parameter<double>("ekf.r_yaw");
    auto u_r = [this](const Eigen::Matrix<double, Z_N, 1> &z) {
      Eigen::Matrix<double, Z_N, Z_N> r;
      // clang-format off
      r << r_x_ * std::abs(z[0]), 0, 0, 0,
          0, r_y_ * std::abs(z[1]), 0, 0,
          0, 0, r_z_ * std::abs(z[2]), 0,
          0, 0, 0, r_yaw_;
      // clang-format on
      return r;
    };
    // P - error estimate covariance matrix
    Eigen::DiagonalMatrix<double, X_N> p0;
    p0.setIdentity();
    tracker_->ekf = std::make_unique<RobotStateEKF>(f, h, u_q, u_r, p0);

    // Subscriber with tf2 message_filter
    // tf2 relevant
    tf2_buffer_ = std::make_shared<tf2_ros::Buffer>(this->get_clock());
    // Create the timer interface before call to waitForTransform,
    // to avoid a tf2_ros::CreateTimerInterfaceException exception
    auto timer_interface = std::make_shared<tf2_ros::CreateTimerROS>(
      this->get_node_base_interface(), this->get_node_timers_interface());
    tf2_buffer_->setCreateTimerInterface(timer_interface);
    tf2_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf2_buffer_);
    // subscriber and filter
    armors_sub_.subscribe(this, "armor_detector/detections", rclcpp::SensorDataQoS().get_rmw_qos_profile());
    target_frame_ = this->declare_parameter("target_frame", "odom");
    tf2_filter_ = std::make_shared<tf2_filter>(armors_sub_,
                                              *tf2_buffer_,
                                              target_frame_,
                                              100,
                                              this->get_node_logging_interface(),
                                              this->get_node_clock_interface(),
                                              std::chrono::duration<int>(1));
    // Register a callback with tf2_ros::MessageFilter to be called when
    // transforms are available
    tf2_filter_->registerCallback(&solver::armorsCallback, this);

    // Publisher
    target_pub_ = this->create_publisher<more_interfaces::msg::Point2d>("armor_solver/target",
                                                                    rclcpp::SensorDataQoS());
    pub_timer_ = this->create_wall_timer(std::chrono::milliseconds(33),
                                        std::bind(&solver::timerCallback, this));
    armor_target_.header.frame_id = "";
  }
  using tf2_filter = tf2_ros::MessageFilter<more_interfaces::msg::Armors>; 

private:

  // The time when the last message was received
  rclcpp::Time last_time_;
  double dt_;

  // Armor tracker
  double s2qx_, s2qy_, s2qz_, s2qyaw_, s2qr_, s2qd_zc_;
  double r_x_, r_y_, r_z_, r_yaw_;
  double lost_time_thres_;
  std::unique_ptr<Tracker> tracker_;

  // Subscriber with tf2 message_filter
  std::string target_frame_;
  std::shared_ptr<tf2_ros::Buffer> tf2_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf2_listener_;
  message_filters::Subscriber<more_interfaces::msg::Armors> armors_sub_;
  more_interfaces::msg::Target armor_target_;
  more_interfaces::msg::Point2d pred;
  std::shared_ptr<tf2_filter> tf2_filter_;

  // Publisher
  rclcpp::Publisher<more_interfaces::msg::Point2d>::SharedPtr target_pub_;
  rclcpp::TimerBase::SharedPtr pub_timer_;

  void armorsCallback(const more_interfaces::msg::Armors::SharedPtr);

  void timerCallback()
  {
      if (target_pub_ && pred.header.frame_id != "") {
          target_pub_->publish(pred);
      }
  }

};



void solver::armorsCallback(const more_interfaces::msg::Armors::SharedPtr armors_msg) {
  // Tranform armor position from image frame to world coordinate
  for (auto &armor : armors_msg->armors) {
    geometry_msgs::msg::PoseStamped ps;
    ps.header = armors_msg->header;
    ps.pose = armor.pose;
    try {
      armor.pose = tf2_buffer_->transform(ps, target_frame_).pose;
    } catch (const tf2::TransformException &ex) {
      RCLCPP_ERROR(this->get_logger(), "Transform error: %s", ex.what());
      return;
    }
  }

  // Init message
  more_interfaces::msg::Target target_msg;
  rclcpp::Time time = armors_msg->header.stamp;
  target_msg.header.stamp = time;
  target_msg.header.frame_id = target_frame_;
  if (tracker_->tracker_state == Tracker::LOST) RCLCPP_INFO(this->get_logger(), "LOST");
  if (tracker_->tracker_state == Tracker::DETECTING) RCLCPP_INFO(this->get_logger(), "DETECTING");
  if (tracker_->tracker_state == Tracker::TEMP_LOST) RCLCPP_INFO(this->get_logger(), "TEMP_LOST");
  if (tracker_->tracker_state == Tracker::TRACKING) RCLCPP_INFO(this->get_logger(), "TRACKING");


  // Update tracker
  if (tracker_->tracker_state == Tracker::LOST) {
    tracker_->init(armors_msg);
    target_msg.tracking = false;
  } else {
    dt_ = (time - last_time_).seconds();
    tracker_->lost_thres = std::abs(static_cast<int>(lost_time_thres_ / dt_));
    tracker_->ekf->setPredictFunc(Predict{dt_, MotionModel::CONSTANT_VEL_ROT});
    tracker_->update(armors_msg);
    // Publish measurement

    if (tracker_->tracker_state == Tracker::DETECTING) {
      target_msg.tracking = false;
    } else if (tracker_->tracker_state == Tracker::TRACKING ||
              tracker_->tracker_state == Tracker::TEMP_LOST) {
      target_msg.tracking = true;
      // Fill target message
      const auto &state = tracker_->target_state;
      target_msg.id = tracker_->tracked_id;
      target_msg.armors_num = static_cast<int>(tracker_->tracked_armors_num);
      target_msg.position.x = state(0);
      target_msg.velocity.x = state(1);
      target_msg.position.y = state(2);
      target_msg.velocity.y = state(3);
      target_msg.position.z = state(4);
      target_msg.velocity.z = state(5);
      target_msg.yaw = state(6);
      target_msg.v_yaw = state(7);
      target_msg.radius_1 = state(8);
      target_msg.radius_2 = tracker_->another_r;
      target_msg.d_zc = state(9);
      target_msg.d_za = tracker_->d_za;
    }
  }
  // Store and Publish the target_msg
  armor_target_ = target_msg;
  last_time_ = time;

  // calculate image pred points
  double xc = target_msg.position.x;
  double yc = target_msg.position.y;
  double zc = target_msg.position.z;
  double yaw = target_msg.yaw;
  double r = target_msg.radius_1;
  double dzc = target_msg.d_zc;
  double xa = xc - r * std::cos(yaw);
  double ya = yc - r * std::sin(yaw);
  double za = zc + dzc;

  std::string target_frame = "camera_optical_frame"; 
  std::string source_frame = "odom";                 

  geometry_msgs::msg::PointStamped world_point;
  world_point.header.frame_id = source_frame;
  world_point.header.stamp = armors_msg->header.stamp;
  world_point.point.x = xa;
  world_point.point.y = ya;
  world_point.point.z = za;

  geometry_msgs::msg::PointStamped camera_point;
  try {
    camera_point = tf2_buffer_->transform(world_point, target_frame);
    std::vector<cv::Point2d> image_points;
    std::vector<cv::Point3d> object_points = { cv::Point3d(camera_point.point.x, camera_point.point.y, camera_point.point.z) };
    cv::Mat rvec = cv::Mat::zeros(3, 1, CV_64F);
    cv::Mat tvec = cv::Mat::zeros(3, 1, CV_64F);
    cv::projectPoints(
        object_points,
        rvec, 
        tvec, 
        camera_matrix, 
        distort_coeffs,
        image_points
    );
    pred.header.frame_id = target_frame;
    pred.header.stamp = armors_msg->header.stamp;
    pred.x = image_points[0].x;
    pred.y = image_points[0].y;

  } catch (tf2::TransformException &ex) {
      RCLCPP_ERROR(this->get_logger(), "TF 变换失败: %s", ex.what());
      return;
  }
    
}
;
}

int main(int argc,char * argv[])
{
  rclcpp::init(argc,argv);
  rclcpp::spin(std::make_shared<auto_aim::solver>());
  rclcpp::shutdown();
  return 0;
}
