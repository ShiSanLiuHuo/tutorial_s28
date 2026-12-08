#include "armor_detector.hpp"

#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

namespace
{
using Corners = std::array<cv::Point2f, 4>;
using Edge = std::array<cv::Point2f, 2>;

const cv::Scalar red(0, 0, 255);
const cv::Scalar orange(0, 165, 255);
const cv::Scalar green(0, 255, 0);

// 两条直线的交点；叉积接近 0 时说明两条线平行或接近平行。
bool findLineIntersection(const cv::Point2f& a, const cv::Point2f& b,
                          const cv::Point2f& c, const cv::Point2f& d,
                          cv::Point2f& intersection)
{
    cv::Point2f ab = b - a;
    cv::Point2f cd = d - c;
    double denominator = ab.x * cd.y - ab.y * cd.x;
    if (std::abs(denominator) < 1e-6)
        return false;
    cv::Point2f ac = c - a;
    double t = (ac.x * cd.y - ac.y * cd.x) / denominator;
    intersection = a + ab * static_cast<float>(t);
    return true;
}

std::vector<cv::RotatedRect> findLightCandidates(const cv::Mat& image,
                                                 float minLength, float maxLength)
{
    // 灰度化、二值化，再查找白色区域的外轮廓。
    cv::Mat grayImage;
    cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);

    cv::Mat binaryImage;
    cv::threshold(grayImage, binaryImage, 150, 255, cv::THRESH_BINARY);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(binaryImage, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 用旋转矩形筛选细长的候选灯条。
    std::vector<cv::RotatedRect> candidateLights;
    for (const auto& contour : contours)
    {
        cv::RotatedRect lightRect = cv::minAreaRect(contour);
        float longSide = std::max(lightRect.size.width, lightRect.size.height);
        float shortSide = std::min(lightRect.size.width, lightRect.size.height);

        if (longSide < minLength || longSide > maxLength || shortSide < 1.0f)
            continue;
        if (longSide / shortSide <= 2.0f)
            continue;

        candidateLights.push_back(lightRect);
    }
    return candidateLights;
}

Corners getCorners(const cv::RotatedRect& rect)
{
    Corners corners;
    rect.points(corners.data());
    return corners;
}

void drawLightBox(cv::Mat& image, const Corners& corners)
{
    for (int i = 0; i < 4; ++i)
        cv::line(image, corners[i], corners[(i + 1) % 4], green, 1);
}

void drawLightCorners(cv::Mat& image, const Corners& corners)
{
    for (const auto& corner : corners)
        cv::circle(image, corner, 2, red, -1);
}

Edge topToBottom(Edge edge)
{
    if (edge[0].y > edge[1].y)
        std::swap(edge[0], edge[1]);
    return edge;
}

bool drawDiagonals(cv::Mat& image, const Edge& left, const Edge& right)
{
    cv::line(image, left[0], right[1], orange, 1);
    cv::line(image, left[1], right[0], orange, 1);

    cv::Point2f center;
    if (!findLineIntersection(left[0], right[1], left[1], right[0], center))
        return false;

    cv::circle(image, center, 2, red, -1);
    return true;
}

int longEdgeIndex(const Corners& corners)
{
    const cv::Point2f first = corners[1] - corners[0];
    const cv::Point2f second = corners[2] - corners[1];
    return first.dot(first) > second.dot(second) ? 0 : 1;
}

// 旋转矩形的长边方向，统一指向画面下方，便于比较两条灯条。
cv::Point2f lightDirection(const Corners& corners)
{
    const int index = longEdgeIndex(corners);
    cv::Point2f axis = corners[index + 1] - corners[index];
    if (axis.y < 0.0f)
        axis = -axis;
    return axis * (1.0f / static_cast<float>(cv::norm(axis)));
}

Edge outsideEdge(const Corners& corners, const cv::Point2f& outward)
{
    int index = longEdgeIndex(corners);
    const int opposite = index + 2;
    const auto midpointSum = [&](int i) { return corners[i] + corners[(i + 1) % 4]; };
    if (midpointSum(opposite).dot(outward) > midpointSum(index).dot(outward))
        index = opposite;
    return topToBottom({corners[index], corners[(index + 1) % 4]});
}
} // namespace

cv::Mat detectArmor(const cv::Mat& image)
{
    cv::Mat annotatedImage = image.clone();
    const auto candidateLights = findLightCandidates(image, 40.0f, 120.0f);
    for (const auto& light : candidateLights)
        drawLightBox(annotatedImage, getCorners(light));
    std::cout << "候选灯条数量: " << candidateLights.size() << std::endl;

    if (candidateLights.size() == 2)
    {
        cv::RotatedRect leftLight = candidateLights[0];
        cv::RotatedRect rightLight = candidateLights[1];
        if (leftLight.center.x > rightLight.center.x)
            std::swap(leftLight, rightLight);

        auto leftCorners = getCorners(leftLight);
        auto rightCorners = getCorners(rightLight);
        drawLightCorners(annotatedImage, leftCorners);
        drawLightCorners(annotatedImage, rightCorners);

        // 沿两灯条中心连线的方向，选出各自远离另一灯条的两个角。
        cv::Point2f betweenLights = rightLight.center - leftLight.center;
        auto projectOntoCenterLine = [&](const cv::Point2f& point) { return point.dot(betweenLights); };
        std::sort(leftCorners.begin(), leftCorners.end(), [&](const cv::Point2f& a, const cv::Point2f& b) {
            return projectOntoCenterLine(a) < projectOntoCenterLine(b);
        });
        std::sort(rightCorners.begin(), rightCorners.end(), [&](const cv::Point2f& a, const cv::Point2f& b) {
            return projectOntoCenterLine(a) > projectOntoCenterLine(b);
        });
        const Edge left = topToBottom({leftCorners[0], leftCorners[1]});
        const Edge right = topToBottom({rightCorners[0], rightCorners[1]});
        if (!drawDiagonals(annotatedImage, left, right))
            std::cout << "对角线无法求交点。" << std::endl;
    }
    else
    {
        std::cout << "候选灯条数量不是 2，暂时无法确定左右灯条。" << std::endl;
    }

    return annotatedImage;
}

bool annotateVideoFrame(cv::Mat& frame)
{
    // 视频里的灯条较短，两个尺寸上限和下限以样例画面为准。
    const auto candidates = findLightCandidates(frame, 18.0f, 80.0f);
    const cv::RotatedRect* bestLeft = nullptr;
    const cv::RotatedRect* bestRight = nullptr;
    float bestScore = std::numeric_limits<float>::infinity();

    for (std::size_t i = 0; i < candidates.size(); ++i)
    {
        const auto& first = candidates[i];
        const float firstLength = std::max(first.size.width, first.size.height);
        const cv::Point2f firstAxis = lightDirection(getCorners(first));

        for (std::size_t j = i + 1; j < candidates.size(); ++j)
        {
            const auto& second = candidates[j];
            const float secondLength = std::max(second.size.width, second.size.height);
            const float lengthRatio = std::min(firstLength, secondLength) /
                                      std::max(firstLength, secondLength);
            if (lengthRatio < 0.68f)
                continue;

            const cv::Point2f centerOffset = second.center - first.center;
            const float spacing = static_cast<float>(cv::norm(centerOffset));
            const float spacingRatio = spacing / ((firstLength + secondLength) / 2.0f);
            if (spacingRatio < 1.35f || spacingRatio > 3.65f)
                continue;

            const cv::Point2f secondAxis = lightDirection(getCorners(second));
            const float parallelism = std::abs(firstAxis.dot(secondAxis));
            const cv::Point2f centerDirection = centerOffset * (1.0f / spacing);
            const float skew = std::max(std::abs(firstAxis.dot(centerDirection)),
                                        std::abs(secondAxis.dot(centerDirection)));
            // 同一块板的两条灯条应近似平行，中心连线应大致垂直于灯条。
            if (parallelism < 0.89f || skew > 0.38f)
                continue;

            // 分数越低，间距越接近样例中的比例，两条灯条也越整齐。
            const float score = std::abs(spacingRatio - 2.55f) + 2.0f * (1.0f - parallelism) +
                                2.0f * skew + (1.0f - lengthRatio);
            if (score < bestScore)
            {
                bestScore = score;
                bestLeft = &first;
                bestRight = &second;
            }
        }
    }

    if (bestLeft == nullptr)
        return false;
    if (bestLeft->center.x > bestRight->center.x)
        std::swap(bestLeft, bestRight);

    const Corners leftCorners = getCorners(*bestLeft);
    const Corners rightCorners = getCorners(*bestRight);
    drawLightBox(frame, leftCorners);
    drawLightBox(frame, rightCorners);
    drawLightCorners(frame, leftCorners);
    drawLightCorners(frame, rightCorners);

    const cv::Point2f betweenLights = bestRight->center - bestLeft->center;
    return drawDiagonals(frame, outsideEdge(leftCorners, -betweenLights),
                         outsideEdge(rightCorners, betweenLights));
}
