#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

using namespace cv;
using namespace std;

// 绿色弹丸检测函数
int detectGreenBullet(Mat &src, Mat &result)
{
    Mat hsv, mask;
    cvtColor(src, hsv, COLOR_BGR2HSV);

    // HSV绿色阈值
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

    result = src.clone();
    int count = 0;

    for(size_t i = 0; i < contours.size(); i++)
    {
        double area = contourArea(contours[i]);
        // ========== 过滤参数（重点，滤除瓶盖） ==========
        if(area < 40 || area > 300)
            continue;

        double perimeter = arcLength(contours[i], true);
        double circularity = 4 * CV_PI * area / (perimeter * perimeter);
        if(circularity < 0.55)
            continue;

        // 绘制红圈
        Point2f center;
        float radius;
        minEnclosingCircle(contours[i], center, radius);
        circle(result, center, (int)radius, Scalar(0,0,255), 2);
        count++;
    }
    putText(result, "Count:" + to_string(count), Point(20,40), FONT_HERSHEY_SIMPLEX, 1, Scalar(0,0,255),2);
    return count;
}

int main()
{
    vector<string> img_names = {"img1.jpg","img2.jpg","img3.jpg","img4.jpg","img5.jpg"};
    for(auto name : img_names)
    {
        Mat img = imread(name);
        if(img.empty())
        {
            cout << name << " >>> 图片读取失败" << endl;
            continue;
        }
        cout << name << " >>> 读取成功，w:" << img.cols << " h:" << img.rows << endl;
        Mat out_img;
        int num = detectGreenBullet(img, out_img);
        cout << name << " 检测绿色弹丸数量: " << num << endl;
        imwrite("out_"+name, out_img);
    }
    return 0;
}

