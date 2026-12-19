// OpenCV基础功能练习：通过LUT方式缩减颜色空间
// author: hamocat (github: GaryGa)
// 2026.12.10
#include <iostream>
#include <opencv2/core/base.hpp>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/utility.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/opencv.hpp>
#include <string>

using namespace cv;

Mat reduction(Mat &I, const uchar* const table_ptr){
    CV_Assert(I.depth() == CV_8U);

    Mat reduced_I;
    Mat LUTtable(1, 256, CV_8U, Scalar::all(0));
    uchar i = 0;
    for(MatIterator_<uchar> it = LUTtable.begin<uchar>();
        it < LUTtable.end<uchar>(); it ++){
            *it = table_ptr[i];
            i ++;
        }

    LUT(I, LUTtable, reduced_I);

    return reduced_I;
}

int main(void) {
    String im_directory = "../data/04_phoenix_fft.png";
    Mat I = imread(im_directory, IMREAD_COLOR);

    if (I.empty()){
        std::cout << "Couldn't read the image: " << im_directory << std::endl;
        return 1;
    }
    imshow("original image", I);
    waitKey(0);

    uchar table[256]{};
    uchar divideWidth = 40;
    for(int i = 0; i < 256; i ++){
        table[i] = (i / divideWidth) * divideWidth;
    }

    double time = (double)getTickCount();
    Mat reduced_I = reduction(I, table);
    double mstime = 1000 * ((double)getTickCount() - time)/getTickFrequency();
    String displayText = "reduced image, cost " + std::to_string(mstime) + " ms";
    if (reduced_I.empty()){
        std::cout << "Reduction failed from: " << im_directory << std::endl;
        return 1;
    }
    imshow(displayText, reduced_I);
    waitKey(0);

    std::cout << "size: " << reduced_I.size() << " type: " << reduced_I.type() << std::endl;

    return 0;
}
