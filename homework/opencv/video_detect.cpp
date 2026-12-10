#include "armor_detector.hpp"

#include <opencv2/videoio.hpp>
#include <cmath>
#include <exception>
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[])
try
{
    if (argc != 1 && argc != 3)
    {
        std::cerr << "用法: " << argv[0] << " [输入视频 输出视频]\n";
        return 1;
    }

    const char* inputPath = argc == 3 ? argv[1] : "data/avi.mp4";
    const std::filesystem::path outputPath = argc == 3 ? argv[2] : "output/avi_result.mp4";

    cv::VideoCapture capture(inputPath);
    if (!capture.isOpened())
    {
        std::cerr << "无法打开输入视频: " << inputPath << '\n';
        return 1;
    }

    const double fps = capture.get(cv::CAP_PROP_FPS);
    cv::Mat frame;
    if (!capture.read(frame))
    {
        std::cerr << "无法读取第一帧: " << inputPath << '\n';
        return 1;
    }
    if (!std::isfinite(fps) || fps <= 0)
    {
        std::cerr << "无法获取输入视频的帧率: " << inputPath << '\n';
        return 1;
    }

    // 保留已有文件，包括用户意外将输入视频作为输出路径的情况。
    if (std::filesystem::exists(std::filesystem::symlink_status(outputPath)))
    {
        std::cerr << "输出路径已存在，请指定新的路径: " << outputPath << '\n';
        return 1;
    }
    if (outputPath.has_parent_path())
        std::filesystem::create_directories(outputPath.parent_path());

    const int codec = cv::VideoWriter::fourcc('m', 'p', '4', 'v');
    cv::VideoWriter writer(outputPath.string(), codec, fps, frame.size());
    if (!writer.isOpened())
    {
        std::cerr << "无法创建输出视频: " << outputPath << '\n';
        return 1;
    }

    int frameCount = 0;
    int annotatedCount = 0;
    do
    {
        if (annotateVideoFrame(frame))
            ++annotatedCount;
        writer.write(frame);
        ++frameCount;
    } while (capture.read(frame));

    writer.release();
    std::cout << "已写入 " << frameCount << " 帧，其中 " << annotatedCount
              << " 帧有标注。输出: " << outputPath << '\n';
    return 0;
}
catch (const std::exception& error)
{
    std::cerr << "视频处理失败: " << error.what() << '\n';
    return 1;
}
