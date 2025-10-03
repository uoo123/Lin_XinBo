#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    cv::Mat image(300, 400, CV_8UC3, cv::Scalar(128, 0, 0));
    
    std::string text = "Hello, World!";
    cv::putText(image, text, cv::Point(50, 150), 
                cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(255, 255, 255), 2);
    
    cv::namedWindow("Hello Window", cv::WINDOW_AUTOSIZE);
    cv::imshow("Hello Window", image);
    
    std::cout << "OpenCV Hello World program running. Press any key to exit." << std::endl;
    
    cv::waitKey(0);
    
    cv::destroyAllWindows();
    return 0;
}
