// armorDetect_opt —— 视频检测
// 与 homework/opencv/armorDetect/armorDetect_video 等价，但：
//   * 结果写到 ../result_opt/，不动原版 result/
//   * 不弹窗（headless），直接输出视频
//   * 结束时打印每帧装甲板数量的分布，便于对比
#include "armorDetect.hpp"

#include <opencv2/videoio.hpp>

#include <chrono>
#include <cstdio>
#include <string>

int main() {
    const std::string inputPath = "../data/avi.mp4";
    const std::string outputPath = "../result_opt/avi.mp4";

    cv::VideoCapture cap(inputPath);
    if (!cap.isOpened()) {
        std::fprintf(stderr, "cannot read video: %s\n", inputPath.c_str());
        return -1;
    }

    double fps = cap.get(cv::CAP_PROP_FPS);
    if (fps <= 0) fps = 30.0;

    cv::Mat frame;
    if (!cap.read(frame) || frame.empty()) {
        std::fprintf(stderr, "cannot read first frame\n");
        return -1;
    }
    const int width = frame.cols;
    const int height = frame.rows;

    cv::VideoWriter writer(outputPath, cv::VideoWriter::fourcc('m', 'p', '4', 'v'),
                           fps, cv::Size(width, height), true);
    if (!writer.isOpened()) {
        std::fprintf(stderr, "cannot open writer: %s\n", outputPath.c_str());
        return -1;
    }

    int frames = 0, zero = 0, one = 0, many = 0;
    int hist[10] = {0};
    int transitions = 0, prev = -1;
    double totalMs = 0.0;

    while (!frame.empty()) {
        const auto t0 = std::chrono::steady_clock::now();
        auto armors = armor::detectArmors(frame);
        const auto t1 = std::chrono::steady_clock::now();
        totalMs += std::chrono::duration<double, std::milli>(t1 - t0).count();

        armor::drawArmors(frame, armors);
        writer.write(frame);

        const int n = static_cast<int>(armors.size());
        hist[n < 9 ? n : 9]++;
        if (n == 0) ++zero;
        else if (n == 1) ++one;
        else ++many;
        if (prev >= 0 && n != prev) ++transitions;
        prev = n;
        ++frames;

        if (!cap.read(frame)) break;
    }

    writer.release();
    cap.release();

    std::printf("frames=%d\n", frames);
    std::printf("0 armors: %d (%.1f%%)\n", zero, 100.0 * zero / frames);
    std::printf("1 armor : %d (%.1f%%)\n", one, 100.0 * one / frames);
    std::printf("2+ armor: %d (%.1f%%)\n", many, 100.0 * many / frames);
    std::printf("count transitions between consecutive frames: %d\n", transitions);
    std::printf("avg detect time: %.2f ms/frame => %.0f fps\n",
                totalMs / frames, 1000.0 * frames / totalMs);
    for (int i = 0; i < 10; ++i)
        if (hist[i]) std::printf("  %d armor(s): %d frames\n", i, hist[i]);
    std::printf("wrote %s\n", outputPath.c_str());
    return 0;
}
