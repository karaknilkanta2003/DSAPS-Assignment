#include <iostream>
#include <opencv2/opencv.hpp>
#include <climits>
#include <cmath>

using namespace std;
using namespace cv;

int calculateEnergy(Mat &img,int x,int y){
    int h=img.rows,w=img.cols;
    int l,r,u,d;
    if(x==0){
        l=w-1;
    }
    else l=x-1;

    if(x==w-1)r=0;
    else r=x+1;

    if(y==0)u=h-1;
    else u=y-1;

    if(y==h-1)d=0;
    else d=y+1;

    //fetch r gb value of neighbours
    //vec3b is da which store 3 value of unsigned value(0-255)
    Vec3b lpix=img.at<Vec3b>(y,l);
    Vec3b rpix=img.at<Vec3b>(y,r);
    Vec3b upix=img.at<Vec3b>(u,x);
    Vec3b dpix=img.at<Vec3b>(d,x);

    int dx=0,dy=0;
    for(int c=0;c<3;c++){
        dx+=(lpix[c]-rpix[c])*(lpix[c]-rpix[c]);
        dy+=(upix[c]-dpix[c])*(upix[c]-dpix[c]);
    }
    return dx+dy;


}

void  findverticalseam(Mat &img, int **energy, int *seam){
    int h=img.rows,w=img.cols;

    int ** dp=new int*[h];
    int ** backtrack=new int*[h];

    for(int i=0;i<h;i++){
        dp[i]=new int[w];
        backtrack[i]=new int[w];
    }

    for(int x=0;x<w;x++)dp[0][x]=energy[0][x];

    for(int y=1;y<h;y++){
        for(int x=0;x<w;x++){
            int minip=dp[y-1][x];
            int idx=x;

            if(x>0 && dp[y-1][x-1]<minip){
                minip=dp[y-1][x-1];
                idx=x-1;
            }

            if(x<w-1 && dp[y-1][x-1]<minip){
                minip=dp[y-1][x+1];
                idx=x+1;
            }

            dp[y][x]=energy[y][x]+minip;
            backtrack[y][x]=idx;
        }
    }

    //min in last row
    int mini=INT_MAX;
    int minind=0;
    for(int x=0;x<w;x++){
        if(dp[h-1][x]<mini){
            mini=dp[h-1][x];
            minind=x;
        }
    }

    seam[h-1]=minind;
    for(int y=h-1;y>0;y--){
        seam[y-1]=backtrack[y][seam[y]];
    }

    for(int i=0;i<h;i++){
        delete[] dp[i];
        delete[] backtrack[i];
    }

    delete[] dp;
    delete backtrack;
}

Mat removeverticalSeam(Mat &img,int *seam){
    int h = img.rows, w = img.cols;
    Mat output(h,w-1,CV_8UC3);

    for(int y=0;y<h;y++){
        int ind=seam[y];

        for(int x=0;x<ind;x++){
            output.at<Vec3b>(y,x)=img.at<Vec3b>(y-x);

        }

        for (int x = ind+1; x < w; x++) {
            output.at<Vec3b>(y, x-1) = img.at<Vec3b>(y, x);
        }
    }
    return output;
}

void computeEneryMap(Mat &img, int **energy){
    int h=img.rows,w=img.cols;
    for(int y=0;y<h;y++){
        for(int x=0;x<w;x++){
            energy[y][x]=calculateEnergy(img,x,y);
        }
    }
}


int main(int argc,char** argv){
    if(argc<4){
        cout<<"Error input file";
        return 0;
    }

    string input=argv[1];
    int targetH=stoi(argv[2]);
    int targetW=stoi(argv[3]);

    Mat img=imread(input);
    if(img.empty()){
        cout<<"Error in loading input file";
        return 0;
    }

    int h=img.rows;
    int w=img.cols;

    while(img.cols>targetW){
        int **energy=new int*[img.rows];
        for(int i=0;i<img.rows;i++){
            energy[i]=new int[img.cols];
        }

        computeEneryMap(img,energy);
        int *seam=new int[img.rows];
        findverticalseam(img,energy,seam);
        img=removeverticalSeam(img,seam);

        for(int i=0;i<h;i++)delete[] energy[i];

        delete[] energy;
        delete[] seam;
    }

}