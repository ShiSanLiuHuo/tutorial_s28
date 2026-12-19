// armorDetect_opt —— 图片检测
// 处理 ../data/ 下的 1.jpg / 2.jpg / 3.jpg（存在 5.jpg 也一起处理），
// 结果写到 ../result_opt/，不动原版 result/。
#include "armorDetect.hpp"

#include <opencv2/imgcodecs.hpp>

#include <cstdio>
#include <string>
#include <vector>

int main() {
    const std::vector<std::string> names = {"1.jpg", "2.jpg", "3.jpg", "5.jpg"};

    for (const auto& name : names) {
        const std::string inPath = "../data/" + name;
        cv::Mat img = cv::imread(inPath, cv::IMREAD_COLOR);
        if (img.empty()) {
            std::printf("skip (cannot read) %s\n", inPath.c_str());
            continue;
        }
        auto armors = armor::detectArmors(img);
        armor::drawArmors(img, armors);

        const std::string outPath = "../result_opt/" + name;
        cv::imwrite(outPath, img);

        std::printf("%s: %zu armor(s)", name.c_str(), armors.size());
        for (const auto& a : armors)
            std::printf("  center=(%.1f, %.1f)", a.center.x, a.center.y);
        std::printf("  -> %s\n", outPath.c_str());
    }
    return 0;
}
