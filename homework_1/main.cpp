#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;

int main() {
	Mat image = Mat::zeros(300, 600, CV_8UC3);
	putText(image, "Hello, world!", Point(120, 153),
	
	FONT_HERSHEY_SIMPLEX, 2, Scalar(255, 191, 0), 2);
	imshow("Hello, world!", image);我23432

	waitKey(0);
	return 0;
}
