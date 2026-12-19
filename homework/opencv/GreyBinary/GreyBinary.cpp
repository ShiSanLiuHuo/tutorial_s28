// OpenCV基础功能练习：将灰度图进行阈值分割
// author: hamocat (github: GaryGa)
// 2026.12.14
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;

Mat origImg, grayImg, dstImg;
int threshold_value = 100;
int threshold_type = 0;
int const max_value = 255;
int const max_type = 4;
std::string const img_dir = "../data/1.jpg";
std::string const window_name = "Threshold_Demo";

void thresholdValue(int, void*);

int main(void){
    origImg = imread(img_dir, IMREAD_COLOR);
    if (origImg.empty()) {
        std::cout << "Couldn't read the image: " << img_dir << std::endl;
        return 1;
    }
    cvtColor(origImg, grayImg, COLOR_BGR2GRAY);

    namedWindow(window_name, WINDOW_NORMAL);
    createTrackbar("threshold_value", window_name, &threshold_value, max_value, thresholdValue);
    waitKey();

    return 0;
}

void thresholdValue(int, void*){
    threshold(grayImg, dstImg, threshold_value, max_value, threshold_type);
    imshow(window_name, dstImg);
}
