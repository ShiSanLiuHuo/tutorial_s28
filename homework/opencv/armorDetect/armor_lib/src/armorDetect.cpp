#include "armorDetect.hpp"
#include <algorithm>
#include <cmath>
#include <opencv2/core.hpp>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <vector>
using namespace cv;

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
    float cosTheta = p1.dot(p2)/(norm(p1) * norm(p2)),
          cosAlpha = 0.8;

    if (std::fabs(cosTheta) >= cosAlpha){return true;}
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
          cosAlpha = 0.15;
    if (std::fabs(cosTheta) < cosAlpha){return true;}
    else {return false;}
}

int findPairs(const std::vector<RotatedRect> &rect, std::vector<int> &validPairs, int &countPairs){
    for (auto it = rect.begin(); it < rect.end(); ++it){
        float longSide = std::max(it->size.width, it->size.height),
              shortSide = std::min(it->size.width, it->size.height);
        if (longSide < 10){validPairs[it - rect.begin()] = -1;}
        if ((longSide <= shortSide * 2) || (longSide >= shortSide * 10)){validPairs[it - rect.begin()] = -1;}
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
            if (norm(it->center - tmpIt->center) > (4 * std::max(norm(thisVec), norm(tmpVec)))){continue;}
            validPairs[it - rect.begin()] = ++countPairs;
            validPairs[tmpIt - rect.begin()] = countPairs;
            break;
        }
    }
    return 0;
}
