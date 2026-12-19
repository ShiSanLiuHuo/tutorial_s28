#pragma once

// armorDetect_opt —— 装甲板灯条识别（优化版）
// 与 homework/opencv/armorDetect/ 原版并存，原版代码与结果未改动。
//
// 设计差异见同目录 README.md，核心是：
//   1. 平行判据用「角度差」而不是向量点积（向量方向可能反号）
//   2. 红色高段阈值的 V 上限改为 255（原版误写成 15/0）
//   3. 用形态学闭+开替代对二值掩模的 blur
//   4. 增加长轴接近竖直的约束，排除背景横条纹
//   5. 配对改为「打分 + 贪心一对一」
//   6. 装甲板中心用两灯条中心连线的中点（与用户的简化一致）

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <vector>

namespace armor {

// 一根候选灯条
struct Lamp {
    cv::RotatedRect rect;   // 最小外接旋转矩形
    cv::Point2f center;     // 矩形中心
    float length;           // 长边长度（像素）
    float width;            // 短边长度（像素）
    float angle;            // 长轴方向，[0, 180) 度
    int color;              // 0 = 红，1 = 蓝
};

// 一块装甲板
struct Armor {
    std::vector<cv::Point2f> corners;  // 四角，顺序：左上、左下、右下、右上
    cv::Point2f center;                // 两灯条中心连线的中点
    float score;                       // 配对得分（越小越可信）
    int color;
    cv::RotatedRect leftBar;           // 左灯条（用于绘制）
    cv::RotatedRect rightBar;          // 右灯条
};

struct Params {
    // ---- HSV 阈值（H: 0..179，S/V: 0..255）----
    cv::Scalar redLow1{0, 100, 150}, redHigh1{20, 255, 255};
    cv::Scalar redLow2{170, 100, 150}, redHigh2{179, 255, 255};
    cv::Scalar blueLow{100, 100, 150}, blueHigh{130, 255, 255};

    // ---- 形态学 ----
    int closeKernel = 5;    // 闭运算：接上被高光/阴影切断的灯条
    int openKernel = 2;     // 开运算：去掉孤立噪点

    // ---- 灯条形状过滤 ----
    double minArea = 20.0, maxArea = 8000.0;
    float minLength = 10.0f;
    float minAspect = 2.0f, maxAspect = 10.0f;
    float maxTilt = 50.0f;  // 长轴与竖直方向的夹角上限（度）

    // ---- 配对判据 ----
    float maxAngleDiff = 20.0f;     // 两灯条长轴夹角上限（度）
    float minLengthRatio = 0.5f;    // 短/长 下限
    float maxPerpCosine = 0.35f;    // 中心连线与灯条长轴的 |cos| 上限
    float minDistRatio = 1.0f;      // 中心距 / 平均灯条长 下限
    float maxDistRatio = 3.5f;      // 上限
};

// 从 BGR 图检测灯条（内部转 HSV）
std::vector<Lamp> findLamps(const cv::Mat& bgr, const Params& p = Params());

// 把灯条两两配对成装甲板（输入为 findLamps 的结果）
std::vector<Armor> pairLamps(const std::vector<Lamp>& lamps, const Params& p = Params());

// 一步完成：检测 + 配对
std::vector<Armor> detectArmors(const cv::Mat& bgr, const Params& p = Params());

// 在图上画出结果（绿框=灯条，橙线=四角连线，红点=四角，品红十字=中心）
void drawArmors(cv::Mat& img, const std::vector<Armor>& armors);

}  // namespace armor
