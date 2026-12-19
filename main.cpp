#include <opencv2/opencv.hpp>
#include <vector>
#include <iostream>

using namespace cv;
using namespace std;

// 最终版本，微调HSV与面积阈值，优化粘连小球识别
int detectGreenBullet(Mat &src, Mat &dst)
{
    dst = src.clone();
    Mat hsv, mask;
    // HSV绿色阈值，可按需微调
    cvtColor(src, hsv, COLOR_BGR2HSV);
    Scalar lower_green = Scalar(35, 60, 40);
    Scalar upper_green = Scalar(77, 255, 255);
    inRange(hsv, lower_green, upper_green, mask);

    // 形态学操作去噪
    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(3,3));
    morphologyEx(mask, mask, MORPH_OPEN, kernel);
    morphologyEx(mask, mask, MORPH_CLOSE, kernel);

    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(mask, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    int count = 0;
    for(auto &cont : contours)
    {
        double area = contourArea(cont);
        // 面积阈值，过滤很小噪点，根据你的图片调
        if(area < 25)
            continue;

        // 圆形度计算：圆形度 = 4π*面积 / (周长^2)
        double perimeter = arcLength(cont, true);
        double circularity = 4 * CV_PI * area / (perimeter * perimeter);
        // 圆形物体，圆形度接近1，低于0.4直接过滤杂物
        if(circularity < 0.4)
            continue;

        count++;
        Rect rect = boundingRect(cont);
        rectangle(dst, rect, Scalar(0,0,255), 2);
        putText(dst, to_string(count), Point(rect.x, rect.y-5), FONT_HERSHEY_SIMPLEX, 0.45, Scalar(0,0,255), 1);
    }

    imwrite("mask_result.jpg", mask); // 保存掩码图片
    return count;
}

int main()
{
    vector<string> img_names = {"img1.jpg", "img2.jpg", "img3.jpg", "img4.jpg", "img5.jpg"};
    for(auto name : img_names)
    {
        Mat src = imread(name);
        if(src.empty())
        {
            cout << "图片读取失败：" << name << endl;
            continue;
        }
        Mat result;
        int num = detectGreenBullet(src, result);
        cout << name << " 检测到弹丸数量：" << num << endl;
        imwrite("out_" + name, result);
    }
    return 0;
}

