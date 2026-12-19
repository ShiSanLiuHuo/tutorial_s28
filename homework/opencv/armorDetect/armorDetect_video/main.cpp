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
             lower_red(15, 255, 255), upper_red(155, 60, 10);

Mat armorDetect(Mat &origImg, Mat &dstImg){
    int countPairs = 0;
    Mat hsvImg, mask, mask_blue, mask_red, mask_lower_red, mask_upper_red, kernel;
    dstImg = origImg.clone();
    cvtColor(origImg, hsvImg, COLOR_BGR2HSV);

    inRange(hsvImg, lower_blue, upper_blue, mask_blue);
    inRange(hsvImg, Scalar(1, 60, 100), lower_red, mask_lower_red);
    inRange(hsvImg, upper_red, Scalar(179, 255, 15), mask_upper_red);
    bitwise_or(mask_lower_red, mask_upper_red, mask_red);
    bitwise_or(mask_blue, mask_red, mask);
    kernel.create(3, 3, CV_8UC1);
    // erode(mask, mask, kernel);
    // dilate(mask, mask, kernel);
    blur(mask, mask, kernel.size());

    std::vector<std::vector<Point>> contours;
    std::vector<Vec4i> hierarchy;
    findContours(mask, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    std::vector<RotatedRect> rects(contours.size());
    std::vector<int> validPairs(contours.size(), 0);
    for (size_t i = 0; i < contours.size(); ++i){
        // drawContours(origImg, contours, (int)i, Scalar(0, 255, 0), 1);
        rects[i] = minAreaRect(contours[i]);
    }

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
    // for (size_t i = 0; i < contours.size(); ++i){
    //     std::cout << i << ": " << validPairs[i] << std::endl;
    // }
    // std::cout << "countPairs: " << countPairs << std::endl;

    return dstImg;
}

int main(){
    const std::string inputPath = "../data/avi.mp4";
    const std::string outputPath = "../result/avi.mp4";

    cv::VideoCapture cap(inputPath);
    if (!cap.isOpened()) {
        std::cerr << "cannot read video: " << inputPath << std::endl;
        return -1;
    }

    double fps = cap.get(cv::CAP_PROP_FPS);
    if (fps <= 0) fps = 25.0;

    int width  = static_cast<int>(cap.get(CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(cap.get(CAP_PROP_FRAME_HEIGHT));

    cv::Mat firstFrame;
    if (!cap.read(firstFrame) || firstFrame.empty()) {
        std::cerr << "cannot read first frame" << std::endl;
        return -1;
    }
    width  = firstFrame.cols;
    height = firstFrame.rows;

    int fourcc = VideoWriter::fourcc('m', 'p', '4', 'v');
    VideoWriter writer(outputPath, fourcc, fps,
                           cv::Size(width, height), true);

    cv::namedWindow("Source", cv::WINDOW_NORMAL);
    cv::namedWindow("Result", cv::WINDOW_NORMAL);

    cv::Mat frame = firstFrame;
    cv::Mat result;
    int frameIdx = 0;

    while (true){
        if (frame.empty()) break;
        armorDetect(frame, result);

        if (result.cols != width || result.rows != height){
            resize(result, result, Size(width, height));
        }
        if (result.type() != CV_8UC3){
            cvtColor(result, result, cv::COLOR_GRAY2BGR);
        }
        writer.write(result);

        imshow("Source", frame);
        imshow("Result", result);

        int key = cv::waitKey(1);
        if (key == 27) break;

        ++frameIdx;
        if (!cap.read(frame)) break;
    }
    writer.release();
    cap.release();
    destroyAllWindows();

    return 0;
}
