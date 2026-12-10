#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <filesystem>
#include <iostream>
#include <system_error>

namespace
{
cv::Mat makeSpectrum(const cv::Mat& grayImage)
{
    cv::Mat floatImage;
    grayImage.convertTo(floatImage, CV_32F);

    cv::Mat complexSpectrum;
    cv::dft(floatImage, complexSpectrum, cv::DFT_COMPLEX_OUTPUT);

    // 分离实部和虚部，再算出每个频率的幅度。
    cv::Mat realAndImaginary[2];
    cv::split(complexSpectrum, realAndImaginary);
    cv::Mat magnitude;
    cv::magnitude(realAndImaginary[0], realAndImaginary[1], magnitude);

    // 对数压缩亮暗差距。加 1 让原本为 0 的幅度也能取对数。
    cv::Mat logMagnitude;
    cv::log(magnitude + 1.0, logMagnitude);

    // 从底部和右侧循环补边，再截回原尺寸，把零频移到中心。
    cv::Mat wrappedSpectrum;
    cv::copyMakeBorder(logMagnitude, wrappedSpectrum, logMagnitude.rows / 2, 0,
                       logMagnitude.cols / 2, 0, cv::BORDER_WRAP);
    const cv::Mat centeredSpectrum = wrappedSpectrum(cv::Rect(0, 0, grayImage.cols, grayImage.rows));

    cv::Mat preview;
    cv::normalize(centeredSpectrum, preview, 0, 255, cv::NORM_MINMAX, CV_8U);
    return preview;
}
} // namespace

int main()
{
    const char* inputPath = "data/04_phoenix_fft.png";
    const std::filesystem::path outputPath = "output/result/phoenix_spectrum.png";

    const cv::Mat grayImage = cv::imread(inputPath, cv::IMREAD_GRAYSCALE);
    if (grayImage.empty())
    {
        std::cerr << "无法读取队标图片: " << inputPath << '\n';
        return 1;
    }

    std::error_code error;
    std::filesystem::create_directories(outputPath.parent_path(), error);
    if (error)
    {
        std::cerr << "无法创建输出目录: " << error.message() << '\n';
        return 1;
    }

    const cv::Mat spectrum = makeSpectrum(grayImage);
    if (!cv::imwrite(outputPath.string(), spectrum))
    {
        std::cerr << "无法保存频谱: " << outputPath << '\n';
        return 1;
    }

    std::cout << "频谱已保存: " << outputPath << '\n';
    return 0;
}
