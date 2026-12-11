// OpenCV基础功能练习：矩阵掩模
// author: hamocat (github: GaryGa)
// 2026.12.11
#include <iostream>
#include <opencv2/core/base.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/saturate.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/opencv.hpp>
using namespace cv;

int mask(const Mat &img, Mat &outputImg, int portion);

int main(void){
    std::string img_directory = "../data/nina.jpg";
    Mat img = imread(img_directory, IMREAD_COLOR);
    if(img.empty()){
        std::cout << "Cannot find image, directory: " << img_directory << std::endl;
        return 1;
    }
    imshow("Original image", img);
    waitKey(0);

    Mat outputImg;
    int portion = 20;

    // 内置过滤工具
    Mat kernel = Mat_<int>({3,3}, {
        0,        -portion,          0,
        -portion,  portion * 4 + 1, -portion,
        0,        -portion,          0
    });
    filter2D( img, outputImg, img.depth(), kernel );

    // 重新造轮子
    // mask(img, outputImg, portion);

    if(outputImg.empty()){
        std::cout << "Mask operation failed in " << img_directory << std::endl;
        return 1;
    }
    imshow("Masked image", outputImg);
    waitKey(0);

    return 0;
}

int mask(const Mat &img, Mat &outputImg, int portion){
    CV_Assert(img.type() == CV_8UC3);

    outputImg.create(img.size(), img.type());
    for (int i = 1; i < outputImg.rows; ++i){
        const Vec3b *now = img.ptr<Vec3b>(i);
        const Vec3b *up = img.ptr<Vec3b>(i - 1);
        const Vec3b *down = img.ptr<Vec3b>(i + 1);

        for (int j = 1; j < outputImg.cols; ++j){
            for (int p = 0; p < 3; ++p){
                outputImg.ptr<Vec3b>(i)[j][p] = saturate_cast<uchar>(
                    (1 + 4 * portion) * now[j][p]
                    - portion * now[j - 1][p] - portion * now[j + 1][p]
                    - portion * up[j][p]      - portion * down[j][p]);
            }
        }
    }
    outputImg.row(0).setTo(Scalar(0));
    outputImg.row(outputImg.rows - 1).setTo(Scalar(0));
    outputImg.col(0).setTo(Scalar(0));
    outputImg.col(outputImg.cols - 1).setTo(Scalar(0));

    return 0;
}
