#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main() {
    // 1. 读取图片 (作业要求：data/04_phoenix_fft.png)
    string img_path = "04_phoenix_fft.png"; 
    Mat img = imread(img_path, IMREAD_GRAYSCALE); // 直接读取为灰度图
    
    if (img.empty()) {
        cout << "图片读取失败，请检查 04_phoenix_fft.png 是否存在！" << endl;
        return -1;
    }

    // 2. 为了傅里叶变换的速度，把图片尺寸扩展到最佳的尺寸 (2的幂次方)
    Mat padded;
    int m = getOptimalDFTSize(img.rows);
    int n = getOptimalDFTSize(img.cols);
    // 在图像边缘补零
    copyMakeBorder(img, padded, 0, m - img.rows, 0, n - img.cols, BORDER_CONSTANT, Scalar::all(0));

    // 3. 为傅里叶变换准备复数空间 (实部为原图，虚部为0)
    Mat planes[] = { Mat_<float>(padded), Mat::zeros(padded.size(), CV_32F) };
    Mat complexI;
    merge(planes, 2, complexI); // 合并成两个通道的复数矩阵

    // 4. 执行离散傅里叶变换 (DFT)
    dft(complexI, complexI);

    // 5. 计算幅值 (把复数转成可以看的图像)
    split(complexI, planes); // 分离实部和虚部
    magnitude(planes[0], planes[1], planes[0]); // 计算幅值：sqrt(实部^2 + 虚部^2)
    Mat magI = planes[0];

    // 6. 转换到对数尺度 (因为幅值范围太大，不转对数根本看不清)
    magI += Scalar::all(1);
    log(magI, magI);

    // 7. 裁剪频谱，让原点居中 (如果尺寸是奇数，需要稍微修剪一下)
    magI = magI(Rect(0, 0, magI.cols & -2, magI.rows & -2));
    int cx = magI.cols / 2;
    int cy = magI.rows / 2;

    Mat q0(magI, Rect(0, 0, cx, cy));   // 左上
    Mat q1(magI, Rect(cx, 0, cx, cy));  // 右上
    Mat q2(magI, Rect(0, cy, cx, cy));  // 左下
    Mat q3(magI, Rect(cx, cy, cx, cy)); // 右下

    Mat tmp;
    q0.copyTo(tmp);
    q3.copyTo(q0);
    tmp.copyTo(q3);

    q1.copyTo(tmp); 
    q2.copyTo(q1);
    tmp.copyTo(q2);

    // 8. 归一化，把数值映射到 0~255，方便显示
    normalize(magI, magI, 0, 1, NORM_MINMAX);

    // 9. 显示频谱图
    namedWindow("Spectrum", WINDOW_NORMAL);
    resizeWindow("Spectrum", 800, 600);
    imshow("Spectrum", magI);

    // 保存结果，方便你交作业
    imwrite("fft_result.jpg", magI * 255); 

    cout << "频谱图已生成，按任意键退出..." << endl;
    waitKey(0);

    return 0;
}