#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

using namespace cv;
using namespace std;

int detectGreenBullet(Mat& src, Mat& dst)
{
    dst = src.clone();
    Mat blur, hsv;
    GaussianBlur(src, blur, Size(5,5), 0);
    cvtColor(blur, hsv, COLOR_BGR2HSV);

    // 两组HSV，同时捕获浅绿（img1）和深绿（img5）
    Scalar lower_light = Scalar(10, 12, 12);
    Scalar upper_light = Scalar(85, 255, 255);
    Scalar lower_dark = Scalar(60, 20, 10);
    Scalar upper_dark = Scalar(100, 255, 255);

    Mat mask1, mask2, mask;
    inRange(hsv, lower_light, upper_light, mask1);
    inRange(hsv, lower_dark, upper_dark, mask2);
    mask = mask1 | mask2;

    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(3,3));
    morphologyEx(mask, mask, MORPH_CLOSE, kernel);
    morphologyEx(mask, mask, MORPH_OPEN, kernel);

    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(mask, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    int count = 0;
    for(auto &cont : contours)
    {
        double area = contourArea(cont);
        // 提高最小面积，过滤img2微小噪点
        if(area < 40 || area > 1400) continue;

        double perimeter = arcLength(cont, true);
        if(perimeter < 1) continue;

        double roundness = 4 * CV_PI * area / (perimeter * perimeter);
        // 圆形度收紧，减少不规则背景
        if(roundness > 0.52)
        {
            count++;
            drawContours(dst, vector<vector<Point>>{cont}, 0, Scalar(0,0,255),2);
        }
    }

    putText(dst, "Count:" + to_string(count), Point(30,40), FONT_HERSHEY_SIMPLEX,1.2,Scalar(0,0,255),2);
    imwrite("output/green_mask.jpg", mask);
    return count;
}

int main()
{
    vector<string> img_names = {
        "img1.jpg",
        "img2.jpg",
        "img3.jpg",
        "img4.jpg",
        "img5.jpg"
    };

    for(auto &name : img_names)
    {
        Mat src = imread(name);
        if(src.empty())
        {
            cout << name << " >>> 图片读取失败！！" << endl;
            continue;
        }
        cout << name << " >>> 读取成功, w:" << src.cols << " h:" << src.rows << endl;

        Mat dst;
        int num = detectGreenBullet(src, dst);
        string save_path = "output/" + name;
        imwrite(save_path, dst);
        cout << name << " 检测绿色弹丸数量：" << num << "\n" << endl;
    }
    return 0;
}

