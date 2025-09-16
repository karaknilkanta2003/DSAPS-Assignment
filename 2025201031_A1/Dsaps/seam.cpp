#include <iostream>
#include <opencv2/opencv.hpp>
#include <climits>
#include <cmath>
#include <string.h>
#include <limits> 

using namespace std;
using namespace cv;
double maximum=numeric_limits<double>::infinity();

double funabs(double x){
    if(x<0)return -x;
    return x;
}
int fun(char * str){
    int ans=0;
    bool flag=0;
    int i=0;
    if(str[i]=='-'){
        flag=1;
        i++;
    }

    while(str[i]!='\0'){
        if(str[i]<'0' || str[i]>'9'){
            cout<<"Error input"<<endl;
            return -1;
        }
        ans=(ans*10)+(str[i]-'0');
        i++;
    }
    if(flag)ans=-1*(ans);
    return ans;
}

double sqrtt(double x){
    if(x<0)return -1;

    if(x==0 || x==1)return x;

    double ans=x;
    double small=1e-9;
    while(true){
        double mid=0.5*(ans+(x/ans));
        if(funabs(mid-ans)<small){
            break;
        }
        ans=mid;
    }
    return ans;
}


int helper(int i,int j,int temp,int wid){
    return (i*wid+j)*3+temp;
}
double *come(unsigned char* img,int wid,int hei){
    int T=wid*hei;
    double *ans=new double[T];

    for(int i=0;i<hei;i++){
        for(int j=0;j<wid;j++){
            int l,r,u,d;
            if(j==0)l=j;
            else l=j-1;

            if(j==wid-1)r=j;
            else r=j+1;

            if(i==0)u=i;
            else u=i-1;

            if(i==hei-1)d=i;
            else d=i+1;

            double d1=0,d2=0;

            for(int k=0;k<3;k++){
                double dx=double(img[helper(i,r,k,wid)])-double(img[helper(i,l,k,wid)]);
                double dy=double(img[helper(d,j,k,wid)])-double(img[helper(u,j,k,wid)]);

                d1+=(dx*dx);
                d2+=(dy*dy);
            }

            ans[i*wid+j]=sqrt(d1+d2);
        }
    }
    return ans;
}

int *fverseam(double *energy,int wid,int hei){
    double *curr=new double[wid*hei];
    int *prev=new int[wid*hei];

    for(int j=0;j<wid;j++){
        curr[j]=energy[j];
        prev[j]=-1;
    }

    for(int i=1;i<hei;i++){
        for(int j=0;j<wid;j++){
            double mini=maximum;
            int ind=j;

            for(int dx=-1;dx<=1;dx++){
                int nc=j+dx;
                if(nc<0 || nc>=wid)continue;

                double temp=curr[(i-1)*wid+nc]+energy[i*wid+j];
                if(temp<mini){
                    mini=temp;
                    ind=nc;
                }
            }
            curr[i*wid+j]=mini;
            prev[i*wid+j]=ind;
        }
    }

    double minimum=maximum;
    int indc=0;
    for(int j=0;j<wid;j++){
        double temp=curr[(hei-1)*wid+j];
        if(temp<minimum){
            minimum=temp;
            indc=j;
        }
    }

    int *seam=new int[hei];
    int cur=indc;
    for(int i=hei-1;i>=0;i--){
        seam[i]=cur;
        cur=prev[i*wid+cur];
    }

    delete[] curr;
    delete[] prev;
    return seam;
}

unsigned char* removeverseam(unsigned char* img,int wid,int hei,int *seam){
    int nwid=wid-1;
    unsigned char* out=new unsigned char[nwid*hei*3];

    for(int i=0;i<hei;i++){
        int s=seam[i];
        int outc=0;
        for(int j=0;j<wid;j++){
            if(j==s)continue;
            for(int k=0;k<3;k++){
                out[(i*nwid+outc)*3+k]=img[(i*wid+j)*3+k];

            }
            outc++;
        }
    }
    return out;
}

void redwid(unsigned char ** img,int wid,int hei,int target){
    //base case
    if(target>=wid)return;
    unsigned char *temp=*img;
    while(wid>target){
        double *energy=come(temp,wid,hei);
        int *seam=fverseam(energy,wid,hei);
        unsigned char* next=removeverseam(temp,wid,hei,seam);

        delete[] energy;
        delete[] seam;
        delete[] temp;
        wid--;
        temp=next;

    }
    *img=temp;
}

unsigned char* transpose(unsigned char* img,int wid,int hei){
    unsigned char* ans=new unsigned char[wid*hei*3];
    for(int i=0;i<hei;i++){
        for(int j=0;j<wid;j++){
            for(int k=0;k<3;k++){
                ans[(j*hei+i)*3+k]=img[(i*wid+j)*3+k];
            }
        }
    }

    return ans;
}


int main(int argc, char ** argv){
    if(argc!=5){
        cout<<"Error in input "<<endl;
        return 0;
    }

    string ippath=argv[1];
    string oppath=argv[2];
    int targetw=fun(argv[3]);
    int targeth=fun(argv[4]);
    //cout<<targetw<<" "<<targeth<<endl;

    //stoting pixels image in 2D array in BGR format
    Mat imgMat=imread(ippath,IMREAD_COLOR);
    // for(int i=0;i<imgMat.rows;i++){
    //     for(int j=0;j<imgMat.cols;j++){
    //         Vec3b pixels=imgMat.at<Vec3b>(i,j);
    //         for(int k=0;k<3;k++){
    //             cout<<(int)pixels[i]<<" ";
    //         }
    //         cout<<endl;
    //     }
    //     cout<<endl;
    // }
    if(imgMat.empty()){
        cout<<"Throw Error"<<endl;
        return 0;
    }
    int wid=imgMat.cols,hei=imgMat.rows;
    if(targetw<=0 || targeth <=0 || targetw>wid || targeth > hei){
        cout<<"Throw error"<<endl;
        return 0;
    }


    //converting to dynamic array
    unsigned char *img=new unsigned char[wid*hei*3];
    for(int i=0;i<imgMat.rows;i++){
        for(int j=0;j<imgMat.cols;j++){
            Vec3b pixels=imgMat.at<Vec3b>(i,j);
            for(int k=0;k<3;k++){
                img[(i*wid+j)*3+k]=pixels[k];
            }
            
        }
        
    }


    //reducing width
    redwid(&img,wid,hei,targetw);

    unsigned char* timg=transpose(img,wid,hei);
    delete [] img;
    int tw=hei;
    int th=wid;

    redwid(&timg,tw,th,targeth);

    img=transpose(timg,tw,th);
    delete[] timg;
    wid=th;
    hei=tw;
    

    Mat outMat(hei,wid,CV_8UC3);
    for(int i=0;i<hei;i++){
        for(int j=0;j<wid;j++){
            Vec3b pixel;
            pixel[0]=img[(i*wid+j)*3+0];
            pixel[1]=img[(i*wid+j)*3+1];
            pixel[2]=img[(i*wid+j)*3+2];
            outMat.at<Vec3b>(i,j)=pixel;
        }
    }

    bool flag=imwrite(oppath,outMat);


    return 0;
    
}
