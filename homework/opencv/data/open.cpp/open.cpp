#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    std::cout << "OpenCV 版本: " << CV_VERSION << std::endl;
    cv::Mat img(500, 500, CV_8UC3, cv::Scalar(0, 0, 0));
    cv::rectangle(img, cv::Point(100, 100), cv::Point(400, 400), cv::Scalar(0, 0, 255), 5);
    cv::imshow("OpenCV Test", img);
    cv::waitKey(0);
    return 0;
}