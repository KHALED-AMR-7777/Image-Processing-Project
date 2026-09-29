#include <iostream>
#include "Image_Class.h"
using namespace std;

template <typename FilterFunc, typename... Args>
void processAndSaveImage(const string& inputPath, FilterFunc filter, const string& outputPath, Args... args)
{
    
    try {
        Image img(inputPath);
        filter(img, args...);
        img.saveImage(outputPath);
    }
    catch (const exception& e) {
        cout << " eror " << endl;
    }
}

// -----------------------------
// Filter 9: Merge Images 
// -----------------------------

void mergeImages(Image &img1, const string &secondImagePath) {
    Image img2(secondImagePath); 

    int minW = min(img1.width, img2.width);
    int minH = min(img1.height, img2.height);

    Image result(minW, minH);

    for (int i = 0; i < minW; i++) {
        for (int j = 0; j < minH; j++) {
            for (int c = 0; c < 3; c++) {
                result(i, j, c) = (img1(i, j, c) + img2(i, j, c)) / 2;
            }
        }
    }

    img1 = result; 
}


// -----------------------------
// Filter 13 : Wano does not have good natural sunlight. Can you fix that?
// -----------------------------

void applySunlightFix(Image &img) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {

            img(i, j, 0) = min(255, img(i, j, 0) + 40); 
            img(i, j, 1) = min(255, img(i, j, 1) + 30); 
            img(i, j, 2) = max(0, img(i, j, 2) - 20);   

        }
    }
}
