#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <filesystem>

using namespace cv;
using namespace std;

int detectGreenBullet(Mat& src, Mat& dst)
{
    dst = src.clone();
    Mat gray, binary;
    cvtColor(src, gray, COLOR_BGR2GRAY);

    adaptiveThreshold(gray, binary, 255, ADAPTIVE_THRESH_GAUSSIAN_C, THRESH_BINARY_INV, 11,2);
    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(3,3));
    morphologyEx(binary, binary, MORPH_CLOSE, kernel);
    morphologyEx(binary, binary, MORPH_OPEN, kernel);

    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(binary, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    int count = contours.size();
    drawContours(dst, contours, -1, Scalar(0,0,255),2);

    putText(dst, "Count:" + to_string(count), Point(20,40), FONT_HERSHEY_SIMPLEX,1.2,Scalar(0,0,255),2);
    imwrite("output/binary_mask.jpg", binary);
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
    filesystem::create_directory("output");

    for(auto &name : img_names)
    {
        Mat src = imread(name);
        if(src.empty())
        {
            cout << name << " >>> 图片读取失败！！" << endl;
            continue;
        }
        // 这一行是新增：打印图片宽高，用来确认读到图片
        cout << name << " >>> 读取成功, 图像宽:" << src.cols << " 高:" << src.rows << endl;

        Mat dst;
        int num = detectGreenBullet(src, dst);
        string save_path = "output/" + name;
        imwrite(save_path, dst);
        cout << name << " 检测绿色弹丸数量,调整HSV阈值：" << num << "\n" << endl;
    }
    return 0;
}

    
