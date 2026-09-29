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
// Filter 1: Grayscale Conversion
// -----------------------------
void applyGrayscale(Image &img) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {

            int red = img(i, j, 0);
            int green = img(i, j, 1);
            int blue = img(i, j, 2);

            int gray = (red + green + blue) / 3;

            img(i, j, 0) = gray;
            img(i, j, 1) = gray;
            img(i, j, 2) = gray;
        }
    }
}

// -----------------------------
// Filter 17 : Flip Image
// -----------------------------


void flipImage(Image &img, bool horizontal = true) {
    Image temp = img;
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {

            int newI = i, newJ = j;

            if (horizontal) newI = img.width - 1 - i;
            else newJ = img.height - 1 - j;

            for (int c = 0; c < 3; c++) {
                img(i, j, c) = temp(newI, newJ, c);
            }

        }
    }
}