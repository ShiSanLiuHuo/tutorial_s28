#include "armorDetect.hpp"
#include <cmath>
#include <cstddef>
#include <opencv2/core.hpp>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>
using namespace cv;

const Scalar lower_blue(80, 170, 70), upper_blue(105, 255, 255),
             lower_red(20, 255, 255), upper_red(170, 70, 50);
Mat origImg, hsvImg, mask, dstImg, kernel;
std::string img_dir = "../data/3.jpg";
std::string dst_dir = "../result/3.jpg";
std::string window_name = "test";
int countPairs = 0;

int main(void){
    origImg = imread(img_dir, IMREAD_COLOR);
    if (origImg.empty()){
        std::cout << "Couldn't read image: " << img_dir << std::endl;
        return 1;
    }
    dstImg = origImg.clone();
    cvtColor(origImg, hsvImg, COLOR_BGR2HSV);

    Mat mask_blue, mask_red, mask_lower_red, mask_upper_red;
    inRange(hsvImg, lower_blue, upper_blue, mask_blue);
    inRange(hsvImg, Scalar(2, 70, 100), lower_red, mask_lower_red);
    inRange(hsvImg, upper_red, Scalar(179, 255, 0), mask_upper_red);
    bitwise_or(mask_lower_red, mask_upper_red, mask_red);
    bitwise_or(mask_blue, mask_red, mask);
    kernel.create(3, 3, CV_8UC1);
    erode(mask, mask, kernel);
    dilate(mask, mask, kernel);
    blur(mask, mask, kernel.size());

    std::vector<std::vector<Point>> contours;
    std::vector<Vec4i> hierarchy;
    findContours(mask, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    // Mat drawing = Mat::zeros(mask.size(), CV_8UC3);
    std::vector<RotatedRect> rects(contours.size());
    std::vector<int> validPairs(contours.size(), 0);
    for (size_t i = 0; i < contours.size(); ++i){
        // drawContours(origImg, contours, (int)i, Scalar(0, 255, 0), 1);
        rects[i] = minAreaRect(contours[i]);
    }
    // line(drawing, rects[1].center, rects[0].center, Scalar(0, 255, 0), 1);

    findPairs(rects, validPairs, countPairs);
    for (int pairNum = 1; pairNum <= countPairs; ++pairNum){
        Point2f center1, center2;
        int cnt = 0;
        for (size_t i = 0; i < contours.size(); ++i){
            if (validPairs[i] == pairNum){
                Point2f endPoints[4]{};
                rects[i].points(endPoints);
                for (int i = 0; i < 4; ++i){
                    line(dstImg, endPoints[i], endPoints[(i + 1) % 4], Scalar(0, 255, 0), 2);
                }
                ++cnt;
                if (cnt == 1){center1 = rects[i].center;}
                else {center2 = rects[i].center;}
            }else{continue;}
        }
        line(dstImg, center1, center2, Scalar(0, 255, 0), 1);
        drawMarker(dstImg, (center1 + center2)/2, Scalar(255, 0, 255), MARKER_CROSS, 10, 2);
    }
    for (size_t i = 0; i < contours.size(); ++i){
        std::cout << i << ": " << validPairs[i] << std::endl;
    }
    std::cout << "countPairs: " << countPairs << std::endl;

    imwrite(dst_dir, dstImg);

    namedWindow(window_name, WINDOW_NORMAL);
    imshow(window_name, dstImg);
    waitKey();

    return 0;
}
