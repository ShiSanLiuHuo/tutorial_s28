#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>

using namespace std;
using namespace cv;

int main() {
    // 1. 读取图片
    string img_path = "2(5).jpg"; 
    Mat img = imread(img_path);
    
    if (img.empty()) {
        cout << "图片读取失败，请检查 1.jpg 是不是在正确的文件夹里！" << endl;
        return -1;
    }

    // 2. 预处理：转灰度，二值化
    Mat gray, binary;
    cvtColor(img, gray, COLOR_BGR2GRAY); 
    // 调高了阈值(190)，过滤掉一些暗的反光，保留高亮灯条
    threshold(gray, binary, 190, 255, THRESH_BINARY);

    // 3. 找轮廓
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(binary, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    // 4. 筛选灯条
    vector<RotatedRect> light_bars; 
    for (size_t i = 0; i < contours.size(); i++) {
        RotatedRect rect = minAreaRect(contours[i]);
        
        float width = rect.size.width;
        float height = rect.size.height;
        if (width > height) swap(width, height); // 保证高度是长边
        
        // 【关键调参】过滤小噪点和水瓶高光
        if (width * height < 200) continue; // 面积太小的直接扔掉
        if (height < 40) continue;          // 高度太短的直接扔掉（针对你的图大概40-50像素以上）
        
        float ratio = height / width; 
        if (ratio < 2.0 || ratio > 12.0) continue; // 放宽一点长宽比范围

        light_bars.push_back(rect);
    }

    // 5. 寻找最合适的一对灯条
    if (light_bars.size() >= 2) {
        float min_distance = 100000; 
        int best_idx1 = -1, best_idx2 = -1;

        // 两两组合，找出距离最合适的一对
        for (size_t i = 0; i < light_bars.size(); i++) {
            for (size_t j = i + 1; j < light_bars.size(); j++) {
                Point2f c1 = light_bars[i].center;
                Point2f c2 = light_bars[j].center;
                float dist = norm(c1 - c2);

                // 假设灯条中心距离在 50 到 800 像素之间才是一对
                if (dist > 50 && dist < 800) {
                    if (dist < min_distance) {
                        min_distance = dist; 
                        best_idx1 = i;
                        best_idx2 = j;
                    }
                }
            }
        }

        // 如果找到了配对
        if (best_idx1 != -1 && best_idx2 != -1) {
            RotatedRect rect1 = light_bars[best_idx1];
            RotatedRect rect2 = light_bars[best_idx2];
            
            // 获取这四个角的坐标
            Point2f vertices1[4], vertices2[4];
            rect1.points(vertices1);
            rect2.points(vertices2);

            // 画绿框，标出四个角（画红点）
            for (int k = 0; k < 4; k++) {
                // 画框
                line(img, vertices1[k], vertices1[(k+1)%4], Scalar(0, 255, 0), 2);
                line(img, vertices2[k], vertices2[(k+1)%4], Scalar(0, 255, 0), 2);
                // 标四角（画红色实心小圆）
                circle(img, vertices1[k], 3, Scalar(0, 0, 255), -1);
                circle(img, vertices2[k], 3, Scalar(0, 0, 255), -1);
            }

            // 连接对角线
            // 为了连起来像参考图，我们连接 "第一根灯条的左上/右上" 到 "第二根灯条的右下/左下"
            // 这里简单处理：连接 矩形1的四角 到 矩形2的对应反向角
            line(img, vertices1[0], vertices2[2], Scalar(0, 165, 255), 1); // 橙黄色线
            line(img, vertices1[1], vertices2[3], Scalar(0, 165, 255), 1); 
            line(img, vertices1[2], vertices2[0], Scalar(0, 165, 255), 1); 
            line(img, vertices1[3], vertices2[1], Scalar(0, 165, 255), 1); 

            // 计算对角线交点（即两根灯条中心点的平均值）
            Point2f armor_center = (rect1.center + rect2.center) / 2;
            
            // 在中心点画一个醒目的红色圆点
            circle(img, armor_center, 4, Scalar(0, 0, 255), -1);
            
            cout << "配对成功，装甲板中心坐标: (" << armor_center.x << ", " << armor_center.y << ")" << endl;
        } else {
            cout << "找到了多个灯条，但没有找到距离合适的一对！" << endl;
        }
    } else {
        cout << "找到的灯条数量不足 2 个，当前找到: " << light_bars.size() << " 个" << endl;
    }

    // 6. 设置窗口并显示
    namedWindow("Result", WINDOW_NORMAL);
    resizeWindow("Result", 800, 600);
    imshow("Result", img); 
    
    // 如果你还想看黑白图，把下面两行的注释解开
    // namedWindow("Binary", WINDOW_NORMAL);
    // imshow("Binary", binary);

    waitKey(0); 
    return 0;
}