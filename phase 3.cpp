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
// Filter 15: Image Skewing
// -----------------------------

// using AI : linear displacement equation 

void skewImage(Image &img) {
    Image result(img.width + img.height , img.height);

    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int c = 0; c < 3; c++) {
                result(i + j , j, c) = img(i, j, c);
            }
        }
    }
    
    img = result; 
}


// -----------------------------
// Filter 16 : Oil painting
// -----------------------------


void applyOilPaintEffect(Image &img) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int c = 0; c < 3; c++) {

                img(i, j, c) = (img(i, j, c) / 50) * 50;

            }
        }
    }
}
