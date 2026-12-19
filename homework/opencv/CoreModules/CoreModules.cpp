// OpenCV基础功能练习：存储、输出图像
// author: hamocat (github: GaryGa)
// 2026.12.09
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/core/cvstd.hpp>
#include <opencv2/core/utility.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/opencv.hpp>

//Mat有哪些成员函数、数据成员？
// channels() 通道数
// isContinuous() 在内存空间中是否连续
// ptr<type>()
// at<type>(i, j)[c] 得到矩阵具体元素的引用
// rows cols data

// 《如何使用 OpenCV 扫描图像、查找表和时间测量》
// 输入格式转换、检测矩阵数值类型：输入流始终为字符串
// Mat的实现--lut为array？ array只是类型别名，为了让lut能接收更多类型
// 尝试写一个版本的reduce

int main(void){
    using namespace cv;
    String exampleImage_path = "../data/1.jpg";
    Mat img = imread(exampleImage_path, IMREAD_GRAYSCALE);
    if(img.empty()){
        std::cout
            << "Could not read the image:"
            << exampleImage_path << std::endl;
        return 1;
    }
    // imshow("Display window", img);
    // int k = waitKey(0);

    // std::cout << img;

    int sz[2] = {2,2};
    Mat L(2,sz, CV_8UC(1), Scalar::all(3));
    std::cout << L;

    // LUT();

    return 0;
}
