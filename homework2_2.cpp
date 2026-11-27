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
        if(area>300)
        {
            approxPolyDP(contours[i],conPoly[i],0.5,true);
            boundRect[i]=boundingRect(conPoly[i]);
            rectangle(img,boundRect[i].tl(),boundRect[i].br(),Scalar(255,255,0),2);
        }
    }

}

Mat imggray,imgcanny,imgbright;

int main()
{
    string path="photo/3.jpg";
    image=imread(path);
    cvtColor(image,imggray,COLOR_BGR2GRAY);
    threshold(imggray, imgbright, 150, 255, THRESH_BINARY);

    Canny(imgbright,imgcanny,25,75);
    Mat kernel=getStructuringElement(MORPH_RECT,Size(5,5));
    dilate(imgcanny,imgDil,kernel);

    rect(image,imgDil);

    //imshow("imggray",imggray);
    imshow("image",image);
    //imshow("canny",imgDil);
    //imshow("bright",imgbright);
    imwrite("homework2_2_result.png", image);
    waitKey(0);
    return 0;

}