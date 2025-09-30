#include<opencv2/opencv.hpp>
#include<iostream>
using namespace std;
using namespace cv;
int main(){
   cv::Mat image=cv::Mat::zeros(300,600,CV_8UC3);
   cv::putText(image,"Hello,World",cv::Point(50,150),
   cv::FONT_HERSHEY_SIMPLEX,2,cv::Scalar(255,255,255),2);
   cv::imshow("Hello,World",image);
   cv::waitKey(0);
   return 0;
}