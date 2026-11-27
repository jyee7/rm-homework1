#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>

using namespace std;
using namespace cv;

Mat imgHSV1,imgHSV2,mask1,mask2,imgDil1,imgDil2;
int hmin1=100, smin1=125, vmin1=228;
int hmax1=119, smax1=255, vmax1=255;

int hmin2=0, smin2=22, vmin2=39;
int hmax2=5, smax2=255, vmax2=255;

void getcontours_B(Mat imgDil,Mat img)
{
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(imgDil,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
    drawContours(img,contours,-1,Scalar(0,255,0),2);
}

void getcontours_R(Mat imgDil,Mat img)
{
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(imgDil,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
    drawContours(img,contours,-1,Scalar(0,255,255),2);
}

int main()
{
    string path="photo/2.png";
    Mat img=imread(path);

    cvtColor(img, imgHSV1, COLOR_BGR2HSV);
    Scalar lower1(hmin1, smin1, vmin1);
    Scalar upper1(hmax1, smax1, vmax1);
    inRange(imgHSV1, lower1, upper1, mask1);

    cvtColor(img, imgHSV2, COLOR_BGR2HSV);
    Scalar lower2(hmin2, smin2, vmin2);
    Scalar upper2(hmax2, smax2, vmax2);
    Mat mask2;
    inRange(imgHSV2, lower2, upper2, mask2);

    Mat kernel=getStructuringElement(MORPH_RECT,Size(3,3));
    
    dilate(mask1,imgDil1,kernel);
    dilate(mask2,imgDil2,kernel);

    getcontours_B(imgDil1,img);
    getcontours_R(imgDil2,img);


    imshow("Original Image", img);
    //imshow("HSV Image", imgHSV1);
    //imshow("Mask Image1", mask1);
    //imshow("Mask Image2", mask2);
    imwrite("homework1_result.png", img);

    waitKey(0);
    return 0;
}