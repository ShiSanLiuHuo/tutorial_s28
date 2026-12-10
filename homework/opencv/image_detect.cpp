#include "armor_detector.hpp"

#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <iostream>

int main(int argc, char* argv[])
{
    cv::Mat image = cv::imread(argc > 1 ? argv[1] : "data/2.jpg");

    if (image.empty())
    {
        std::cout << "图片读取失败" << std::endl;
        return 1;
    }

    cv::Mat annotatedImage = detectArmor(image);

    // 可选第二个参数：保存结果并退出，方便检查不同图片。
    if (argc > 2)
    {
        if (!cv::imwrite(argv[2], annotatedImage))
        {
            std::cerr << "保存结果失败: " << argv[2] << std::endl;
            return 1;
        }
        return 0;
    }
    cv::imshow("result", annotatedImage);
    cv::waitKey(0);
    return 0;
}
