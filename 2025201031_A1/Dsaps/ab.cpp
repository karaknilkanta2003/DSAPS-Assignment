// 202520xxxx_A1_Q1.cpp
// Seam Carving (vertical & horizontal) using OpenCV (C++)
// - Energy computed with in-built Sobel (dual-gradient)
// - Seam found by dynamic programming (cumulative minimum energy)
// - Seam removed and image displayed after each seam removal
// Note: C++ STL containers like std::vector are NOT used (use raw arrays instead).

#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <cmath>

using namespace cv;
using namespace std;

// Compute energy using Sobel operator (dual-gradient magnitude)
void computeEnergy(const Mat &img, Mat &energy) {
    Mat gray;
    if (img.channels() == 3) cvtColor(img, gray, COLOR_BGR2GRAY);
    else gray = img.clone();

    Mat dx, dy;
    Sobel(gray, dx, CV_32F, 1, 0, 3);
    Sobel(gray, dy, CV_32F, 0, 1, 3);

    magnitude(dx, dy, energy); // energy is CV_32F
}

void findVerticalSeam(const Mat &energy, int *seam_out) {
    int rows = energy.rows;
    int cols = energy.cols;

    float *cum_prev = new float[cols];
    float *cum_curr = new float[cols];
    int *parent = new int[rows * cols];

    for (int c = 0; c < cols; ++c) cum_prev[c] = energy.at<float>(0, c);

    for (int r = 1; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int bestc = c;
            float bestval = cum_prev[c];
            if (c > 0 && cum_prev[c-1] < bestval) { bestval = cum_prev[c-1]; bestc = c-1; }
            if (c + 1 < cols && cum_prev[c+1] < bestval) { bestval = cum_prev[c+1]; bestc = c+1; }
            cum_curr[c] = energy.at<float>(r, c) + bestval;
            parent[r*cols + c] = bestc;
        }
        float *tmp = cum_prev; cum_prev = cum_curr; cum_curr = tmp;
    }

    int minc = 0;
    float minval = cum_prev[0];
    for (int c = 1; c < cols; ++c) if (cum_prev[c] < minval) { minval = cum_prev[c]; minc = c; }

    int curc = minc;
    for (int r = rows - 1; r >= 0; --r) {
        seam_out[r] = curc;
        if (r > 0) curc = parent[r*cols + curc];
    }

    delete[] cum_prev;
    delete[] cum_curr;
    delete[] parent;
}

Mat removeVerticalSeam(const Mat &img, const int *seam) {
    int rows = img.rows;
    int cols = img.cols;

    Mat out(rows, cols - 1, img.type());

    for (int r = 0; r < rows; ++r) {
        int sc = seam[r];
        if (sc > 0) {
            Mat srcRow = img.row(r).colRange(0, sc);
            Mat dstRow = out.row(r).colRange(0, sc);
            srcRow.copyTo(dstRow);
        }
        if (sc + 1 < cols) {
            Mat srcRow = img.row(r).colRange(sc + 1, cols);
            Mat dstRow = out.row(r).colRange(sc, cols - 1);
            srcRow.copyTo(dstRow);
        }
    }

    return out;
}

Mat drawSeam(const Mat &img, const int *seam) {
    Mat vis = img.clone();
    for (int r = 0; r < vis.rows; ++r) {
        int c = seam[r];
        if (c >= 0 && c < vis.cols) {
            Vec3b &pix = vis.at<Vec3b>(r, c);
            pix[2] = 255;
            pix[1] = 0;
            pix[0] = 0;
        }
    }
    return vis;
}

void reduceWidth(Mat &img, int targetWidth) {
    int curW = img.cols;
    int curH = img.rows;

    int seamCount = curW - targetWidth;
    if (seamCount <= 0) return;

    namedWindow("SeamCarving", WINDOW_AUTOSIZE);

    for (int s = 0; s < seamCount; ++s) {
        Mat energy;
        computeEnergy(img, energy);

        Mat energy32;
        if (energy.type() != CV_32F) energy.convertTo(energy32, CV_32F);
        else energy32 = energy;

        int *seam = new int[curH];
        findVerticalSeam(energy32, seam);

        Mat vis = drawSeam(img, seam);
        imshow("SeamCarving", vis);
        waitKey(100);

        Mat reduced = removeVerticalSeam(img, seam);
        delete[] seam;
        img = reduced;

        imshow("SeamCarving", img);
        waitKey(100);
    }
}

void reduceHeight(Mat &img, int targetHeight) {
    Mat transposed;
    transpose(img, transposed);
    reduceWidth(transposed, targetHeight);
    Mat result;
    transpose(transposed, result);
    img = result;
}

int main(int argc, char** argv) {
    if (argc < 5) {
        cout << "Usage: " << argv[0] << " <input_image> <output_image> <out_width> <out_height>\n";
        cout << "Example: ./a.out input.jpg output.jpg 300 200\n";
        return -1;
    }

    string inPath = argv[1];
    string outPath = argv[2];
    int outW = atoi(argv[3]);
    int outH = atoi(argv[4]);

    Mat img = imread(inPath, IMREAD_COLOR);
    if (img.empty()) {
        cerr << "Cannot open image: " << inPath << "\n";
        return -1;
    }

    cout << "Original size: " << img.cols << " x " << img.rows << "\n";
    cout << "Target size: " << outW << " x " << outH << "\n";

    if (outW < img.cols) reduceWidth(img, outW);
    if (outH < img.rows) reduceHeight(img, outH);

    namedWindow("SeamCarving_Final", WINDOW_AUTOSIZE);
    imshow("SeamCarving_Final", img);
    imwrite(outPath, img);
    cout << "Finished. Saved result to: " << outPath << "\n";
    waitKey(0);

    return 0;
}
