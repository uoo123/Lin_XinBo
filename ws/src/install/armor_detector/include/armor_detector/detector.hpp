#ifndef AUTO_AIM__DETECTOR_HPP
#define AUTO_AIM__DETECTOR_HPP

#include <list>
#include <opencv2/opencv.hpp>

#include "armor_detector/armor.hpp"

namespace auto_aim
{
class Detector
{
public:
  Detector(){
    net_ = cv::dnn::readNetFromONNX("/home/dududu/Desktop/project/ws/src/armor_detector/yolox.onnx"); 
  
    if (net_.empty()) {
      throw std::runtime_error("Failed to load tiny_resnet.onnx! Check file path and existence.");
    }
  }
  std::list<Armor> detect(const cv::Mat & bgr_img);

private:
  bool check_geometry(const Lightbar & lightbar);
  bool check_geometry(const Armor & armor);
  bool check_name(const Armor & armor);
  cv::dnn::Net net_;
  Color get_color(const cv::Mat & bgr_img, const std::vector<cv::Point> & contour);
  cv::Mat get_pattern(const cv::Mat & bgr_img, const Armor & armor);

  void classify(Armor & armor);
};
;
}  // namespace auto_aim

#endif
