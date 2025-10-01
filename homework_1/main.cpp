#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    
    cv::Mat image = cv::Mat::zeros(400, 600, CV_8UC3);
    
    cv::putText(image, "Hello OpenCV!", cv::Point(150, 200),
                cv::FONT_HERSHEY_SIMPLEX, 1.5, cv::Scalar(0, 255, 255), 3);
    
    cv::namedWindow("Hello World", cv::WINDOW_AUTOSIZE);
    cv::imshow("Hello World", image);
    
    std::cout << "Press any key to exit..." << std::endl;
    
    cv::waitKey(0);
    
    return 0;
}