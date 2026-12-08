#pragma once

#include <opencv2/core/mat.hpp>

// 接收彩色图像，返回标注后的图像。
cv::Mat detectArmor(const cv::Mat& image);

// 在视频帧上标记一块清晰可见的板，返回是否画出了标注。
bool annotateVideoFrame(cv::Mat& frame);
