#include<opencv2/opencv.hpp>
#include<iostream>
int main()
{
cv::Mat image = cv::Mat::zeros(400,600,CV_8UC3);
std::string text="Hello World";
cv::Point textOrg(50,200);
int fontFace = cv::FONT_HERSHEY_COMPLEX;
double fontScale = 1.5;
cv::Scalar color(0,255,255);
int thickness = 2;
cv::putText(image,text,textOrg,fontFace,fontScale,color,thickness);
cv::rectangle(image,cv::Point(30,150),cv::Point(570,250),cv::Scalar(255,0,0),3);
cv::imshow("OpenCV Hello World",image);

std::cout<<"OpenCV Hello World程序正在运行！"<<std::endl;
std::cout<<"按任意键关闭窗口..."<<std::endl;

cv::waitKey(0);

cv::imwrite("hello_opencv.jpg",image);
std::cout<<"图像已保存为 hello_opencv.jpg"<<std::endl;

return 0;

}
