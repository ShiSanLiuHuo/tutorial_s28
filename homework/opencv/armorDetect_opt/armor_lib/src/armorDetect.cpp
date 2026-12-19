#include "armorDetect.hpp"

#include <algorithm>
#include <cmath>

namespace armor {
namespace {

// 旋转矩形「长轴方向」，归一化到 [0, 180) 度。
// 用 points() 求两条邻边再取较长的那条，避免直接依赖 OpenCV 对 angle 的定义。
float axisAngle(const cv::RotatedRect& rr) {
    cv::Point2f pts[4];
    rr.points(pts);
    const cv::Point2f e1 = pts[1] - pts[0];
    const cv::Point2f e2 = pts[2] - pts[1];
    const cv::Point2f e = (cv::norm(e1) >= cv::norm(e2)) ? e1 : e2;
    float a = std::atan2(e.y, e.x) * 180.0f / static_cast<float>(CV_PI);
    a = std::fmod(a + 180.0f, 180.0f);
    if (a < 0.0f) a += 180.0f;
    return a;
}

// 两条直线（无向）的夹角，[0, 90]
float angleDiff(float a, float b) {
    float d = std::fabs(a - b);
    if (d > 90.0f) d = 180.0f - d;
    return d;
}

// 长轴偏离竖直方向的角度，[0, 90]
float tiltFromVertical(float a) {
    return std::fabs(a - 90.0f);
}

// 把四个角排成：左上、左下、右下、右上
void orderCorners(std::vector<cv::Point2f>& p) {
    std::sort(p.begin(), p.end(),
              [](const cv::Point2f& a, const cv::Point2f& b) { return a.y < b.y; });
    cv::Point2f top1 = p[0], top2 = p[1], bot1 = p[2], bot2 = p[3];
    if (top1.x > top2.x) std::swap(top1, top2);
    if (bot1.x > bot2.x) std::swap(bot1, bot2);
    p = {top1, bot1, bot2, top2};
}

}  // namespace

std::vector<Lamp> findLamps(const cv::Mat& bgr, const Params& p) {
    std::vector<Lamp> out;
    if (bgr.empty()) return out;

    cv::Mat hsv;
    cv::cvtColor(bgr, hsv, cv::COLOR_BGR2HSV);

    cv::Mat red1, red2, red, blue, mask;
    cv::inRange(hsv, p.redLow1, p.redHigh1, red1);
    cv::inRange(hsv, p.redLow2, p.redHigh2, red2);
    cv::bitwise_or(red1, red2, red);
    cv::inRange(hsv, p.blueLow, p.blueHigh, blue);
    cv::bitwise_or(red, blue, mask);

    if (p.closeKernel > 1) {
        cv::morphologyEx(mask, mask, cv::MORPH_CLOSE,
                         cv::getStructuringElement(cv::MORPH_RECT,
                                                   cv::Size(p.closeKernel, p.closeKernel)));
    }
    if (p.openKernel > 1) {
        cv::morphologyEx(mask, mask, cv::MORPH_OPEN,
                         cv::getStructuringElement(cv::MORPH_RECT,
                                                   cv::Size(p.openKernel, p.openKernel)));
    }

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Mat contourMask = cv::Mat::zeros(mask.size(), CV_8U);
    for (size_t i = 0; i < contours.size(); ++i) {
        const auto& c = contours[i];
        if (c.size() < 4) continue;
        const double area = cv::contourArea(c);
        if (area < p.minArea || area > p.maxArea) continue;

        cv::RotatedRect rr = cv::minAreaRect(c);
        const float L = std::max(rr.size.width, rr.size.height);
        const float S = std::min(rr.size.width, rr.size.height);
        if (L < p.minLength) continue;
        const float aspect = L / std::max(1.0f, S);
        if (aspect < p.minAspect || aspect > p.maxAspect) continue;

        const float ang = axisAngle(rr);
        if (tiltFromVertical(ang) > p.maxTilt) continue;

        // 颜色：该轮廓像素落在红掩模还是蓝掩模里
        contourMask.setTo(0);
        cv::drawContours(contourMask, contours, static_cast<int>(i),
                         cv::Scalar(255), cv::FILLED);
        const int nRed = cv::countNonZero(red & contourMask);
        const int nBlue = cv::countNonZero(blue & contourMask);

        Lamp lamp;
        lamp.rect = rr;
        lamp.center = rr.center;
        lamp.length = L;
        lamp.width = S;
        lamp.angle = ang;
        lamp.color = (nRed >= nBlue) ? 0 : 1;
        out.push_back(lamp);
    }
    return out;
}

std::vector<Armor> pairLamps(const std::vector<Lamp>& lamps, const Params& p) {
    struct Cand { float score; size_t i, j; };
    std::vector<Cand> cands;

    for (size_t i = 0; i < lamps.size(); ++i) {
        for (size_t j = i + 1; j < lamps.size(); ++j) {
            const Lamp& a = lamps[i];
            const Lamp& b = lamps[j];
            if (a.color != b.color) continue;

            const float dAng = angleDiff(a.angle, b.angle);
            if (dAng > p.maxAngleDiff) continue;

            float ratio = a.length / b.length;
            if (ratio > 1.0f) ratio = 1.0f / ratio;
            if (ratio < p.minLengthRatio) continue;

            const cv::Point2f d = b.center - a.center;
            const float dist = cv::norm(d);
            if (dist < 1e-3f) continue;

            const float rad = a.angle * static_cast<float>(CV_PI) / 180.0f;
            const cv::Point2f axis(std::cos(rad), std::sin(rad));
            const float cosPerp = std::fabs(d.dot(axis)) / dist;
            if (cosPerp > p.maxPerpCosine) continue;

            const float distRatio = dist / ((a.length + b.length) * 0.5f);
            if (distRatio < p.minDistRatio || distRatio > p.maxDistRatio) continue;

            const float score = dAng * 0.05f + cosPerp
                              + (1.0f - ratio) * 0.5f
                              + std::fabs(distRatio - 2.0f) * 0.2f;
            cands.push_back({score, i, j});
        }
    }

    std::sort(cands.begin(), cands.end(),
              [](const Cand& x, const Cand& y) { return x.score < y.score; });

    std::vector<Armor> armors;
    std::vector<bool> used(lamps.size(), false);
    for (const auto& c : cands) {
        if (used[c.i] || used[c.j]) continue;
        used[c.i] = used[c.j] = true;

        const Lamp& a = lamps[c.i];
        const Lamp& b = lamps[c.j];

        // 两灯条 8 个角点合在一起取最小外接旋转矩形 = 装甲板外框
        std::vector<cv::Point2f> pts;
        cv::Point2f e1[4], e2[4];
        a.rect.points(e1);
        b.rect.points(e2);
        for (auto& q : e1) pts.push_back(q);
        for (auto& q : e2) pts.push_back(q);
        cv::RotatedRect box = cv::minAreaRect(pts);

        std::vector<cv::Point2f> corners(4);
        box.points(corners.data());
        orderCorners(corners);

        Armor arm;
        arm.corners = corners;
        arm.score = c.score;
        arm.color = a.color;
        // 中心：两灯条中心连线的中点（与用户的简化写法一致）
        arm.center = (a.center + b.center) * 0.5f;
        if (a.center.x <= b.center.x) { arm.leftBar = a.rect;  arm.rightBar = b.rect; }
        else                          { arm.leftBar = b.rect;  arm.rightBar = a.rect; }
        armors.push_back(arm);
    }
    return armors;
}

std::vector<Armor> detectArmors(const cv::Mat& bgr, const Params& p) {
    return pairLamps(findLamps(bgr, p), p);
}

void drawArmors(cv::Mat& img, const std::vector<Armor>& armors) {
    for (const auto& arm : armors) {
        cv::Point2f lb[4], rb[4];
        arm.leftBar.points(lb);
        arm.rightBar.points(rb);
        for (int k = 0; k < 4; ++k) {
            cv::line(img, lb[k], lb[(k + 1) % 4], cv::Scalar(255, 255, 0), 2);  // 青：左灯条
            cv::line(img, rb[k], rb[(k + 1) % 4], cv::Scalar(255, 255, 0), 2);  // 青：右灯条
        }
        for (int k = 0; k < 4; ++k)                                             // 装甲板外框
            cv::line(img, arm.corners[k], arm.corners[(k + 1) % 4],
                     cv::Scalar(0, 165, 255), 1);
        cv::line(img, arm.corners[0], arm.corners[2], cv::Scalar(0, 165, 255), 1);
        cv::line(img, arm.corners[1], arm.corners[3], cv::Scalar(0, 165, 255), 1);
        for (const auto& q : arm.corners)
            cv::circle(img, q, 3, cv::Scalar(0, 0, 255), cv::FILLED);
        cv::drawMarker(img, arm.center, cv::Scalar(255, 0, 255), cv::MARKER_CROSS, 14, 2);
    }
}

}  // namespace armor
