// author: hamocat (github: GaryGa)
// OpenCV基础功能练习之进行HSV颜色空间的阈值分割、开运算形态学处理。
// 2026.12.15
//
// 实现了轮廓查找、外接矩形。
// 2026.12.16
//
// 基本实现判断灯条的框架。
// 这样写下去已经要将装甲板识别的功能实现了，应将原名HSV_Range更名。
// 2026.12.17
//
// 闹麻了，debug半天发现被运算优先级坑死了，尽量多加括号啊。
// 以及发现图像的二维坐标y轴是从上往下的，和常见的平面直角坐标系不同。
// 正式更名为armorDetect
// 2026.12.19
#include <algorithm>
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

Mat origImg, hsvImg, mask, dstImg, kernel;
std::string img_dir = "../data/3.jpg";
std::string window_name = "test";
int countPairs = 0;

int findLongSide(RotatedRect rect, Point2f &p);

bool nearlyParallel(const Point2f p1, const Point2f p2);

bool nearlyEqualLength(const Point2f p1, const Point2f p2);

bool nearlyPrependicular(Point2f p1, Point2f p2);

int findPairs(const std::vector<RotatedRect> &rect, std::vector<int> &validPairs);

int main(void){
    origImg = imread(img_dir, IMREAD_COLOR);
    if (origImg.empty()){
        std::cout << "Couldn't read image: " << img_dir << std::endl;
        return 1;
    }
    cvtColor(origImg, hsvImg, COLOR_BGR2HSV);

    cv::Scalar lower_blue(80, 100, 100);
    cv::Scalar upper_blue(130, 255, 255);
    inRange(hsvImg, lower_blue, upper_blue, mask);
    kernel.create(5, 5, CV_8UC1);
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

    findPairs(rects, validPairs);
    for (int pairNum = 1; pairNum <= countPairs; ++pairNum){
        Point2f center1, center2;
        int cnt = 0;
        for (size_t i = 0; i < contours.size(); ++i){
            if (validPairs[i] == pairNum){
                Point2f endPoints[4]{};
                rects[i].points(endPoints);
                for (int i = 0; i < 4; ++i){
                    line(origImg, endPoints[i], endPoints[(i + 1) % 4], Scalar(0, 255, 0), 2);
                }
                ++cnt;
                if (cnt == 1){center1 = rects[i].center;}
                else {center2 = rects[i].center;}
            }else{continue;}
        }
        line(origImg, center1, center2, Scalar(0, 255, 0), 1);
        drawMarker(origImg, (center1 + center2)/2, Scalar(255, 0, 255), MARKER_CROSS, 10, 2);
    }

    for (size_t i = 0; i < contours.size(); ++i){
        std::cout << i << ": " << validPairs[i] << std::endl;
    }
    std::cout << "countPairs: " << countPairs << std::endl;

    // bitwise_and(origImg, origImg, dstImg, mask);
    namedWindow(window_name, WINDOW_NORMAL);
    imshow(window_name, origImg);
    waitKey();

    return 0;
}

int findLongSide(RotatedRect rect, Point2f &p){
    Point2f v1, v2;
    Point2f endPoints[4];
    rect.points(endPoints);
    v1 = endPoints[0] - endPoints[1];
    v2 = endPoints[1] - endPoints[2];
    if (norm(v1) > norm(v2)){p = v1;}
    else {p = v2;}

    return 0;
}

bool nearlyParallel(const Point2f p1, const Point2f p2){
    float cosTheta = p1.dot(p2)/norm(p1)*norm(p2),
          cosAlpha = 0.75;

    if (cosTheta >= cosAlpha){return true;}
    else {return false;}
}

bool nearlyEqualLength(const Point2f p1, const Point2f p2){
    float lenMax = std::max(norm(p1), norm(p2)),
          lenMin = std::min(norm(p1), norm(p2)),
          proportion = 2.5;
    if (lenMax > lenMin * proportion){return false;}
    else {return true;}
}

bool nearlyPrependicular(Point2f p1, Point2f p2){
    float cosTheta = p1.dot(p2)/(norm(p1) * norm(p2)),
          cosAlpha = 0.2;
    if (std::fabs(cosTheta) < cosAlpha){return true;}
    else {return false;}
}

int findPairs(const std::vector<RotatedRect> &rect, std::vector<int> &validPairs){
    for (auto it = rect.begin(); it < rect.end(); ++it){
        float longSide = std::max(it->size.width, it->size.height),
              shortSide = std::min(it->size.width, it->size.height);
        if (longSide <= shortSide * 2){validPairs[it - rect.begin()] = -1;}
    }
    for (auto it = rect.begin(); it < rect.end(); ++it){
        if (validPairs[it - rect.begin()] != 0){continue;}
        Point2f thisVec;
        findLongSide((*it), thisVec);
        for (auto tmpIt = it + 1; tmpIt < rect.end(); ++tmpIt){
            if (validPairs[tmpIt - rect.begin()] != 0){continue;}
            Point2f tmpVec;
            findLongSide((*tmpIt), tmpVec);
            if (!nearlyParallel(thisVec, tmpVec)){continue;}
            if (!nearlyEqualLength(thisVec, tmpVec)){continue;}
            Point2f centerVec = it->center - tmpIt->center;
            if (!nearlyPrependicular(thisVec, centerVec)){continue;}
            if (!nearlyPrependicular(tmpVec, centerVec)){continue;}

            validPairs[it - rect.begin()] = ++countPairs;
            validPairs[tmpIt - rect.begin()] = countPairs;
        }
    }
    return 0;
}
