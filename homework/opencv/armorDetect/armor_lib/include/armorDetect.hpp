#pragma once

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

int findLongSide(RotatedRect rect, Point2f &p);

bool nearlyParallel(const Point2f p1, const Point2f p2);

bool nearlyEqualLength(const Point2f p1, const Point2f p2);

bool nearlyPrependicular(Point2f p1, Point2f p2);

int findPairs(const std::vector<RotatedRect> &rect, std::vector<int> &validPairs, int &countPairs);
