#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <iostream>

using namespace std;
using namespace cv;

Mat imgHSV,mask,image,imgDil;
int hmin=0, smin=93, vmin=189;
int hmax=74, smax=255, vmax=255;

void rect(Mat img,Mat mask)
{
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(mask,contours,hierarchy,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
    vector<vector<Point>> conPoly(contours.size());
    vector<Rect> boundRect(contours.size());
    for(int i=0;i<contours.size();i++)
    {
        int area=contourArea(contours[i]);
        if(area>500)
        {
            approxPolyDP(contours[i],conPoly[i],0.5,true);
            boundRect[i]=boundingRect(conPoly[i]);
            rectangle(img,boundRect[i].tl(),boundRect[i].br(),Scalar(255,255,0),2);
        }
    }

}

int main()
{
    string path="photo/3.jpg";
    Mat img=imread(path);
    cvtColor(img,imgHSV,COLOR_BGR2HSV);
    Scalar lower(hmin, smin, vmin);
    Scalar upper(hmax, smax, vmax);
    inRange(imgHSV, lower, upper, mask);
    Mat kernel=getStructuringElement(MORPH_RECT,Size(7,7));
    dilate(mask,imgDil,kernel);
    //imshow("mask",imgDil);

    rect (img,imgDil);
    imshow("image",img);
    imwrite("homework2_1_result.png", img);
    waitKey(0);
    return 0;

}