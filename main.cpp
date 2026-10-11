
// Course: CS213 - Object Oriented Programming - 2026/2027 - FCAI
// Doctor : Dr. Mohamed El-Ramly
// Program: Baby Photoshop 
// File Name : CS213_A1_Part2_[S5,S6]_[20250066]_[20250211]_[20250257]_[20250453].cpp

// Video Demo (Google Drive) : https://drive.google.com/drive/folders/1p23k9UPNZqgbNlRb_LnY_ejdWa7VvS8t?usp=drive_link
// Shared Document : https://docs.google.com/document/d/1FREmIFEEfI-KiCpuww-zJyd7dtvDBpxhbhjySg69i_Y/edit?tab=t.0


/*
 --> Team Members, IDs, and Work Breakdown:-

  1. Ahmed Nasser    20250066 (s19,s20)   4 Image Processing Filters ----> Number:1,5,9,13     (Grayscale Conversion,Flip Image,Merge Images,natural sunlight)
  2. Khaled Amr      20250211 (s5,s6)     4 Image Processing Filters ----> Number:2,6,10,14    (Black and White,Rotate Image,Detect Images,Old TV)
  3. Zeyad Mohammed  20250257 (s23,s24)   4 Image Processing Filters ----> Number:3,7,11,15    (Invert Image,Darken and Lighten Image,Crop image,Purple filter)
  4. Amr Emad        20250453 (s5,s6)     4 Image Processing Filters ----> Number:4,8,12,16    (Adding Frame,Resizing Image,Blur filter,Infrared filter)

 --> Menu with Amr Emad

*/

#define _CRT_SECURE_NO_WARNINGS
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <iostream>
#include <string>
#include <cmath>
#include <ctime>
#include <algorithm>
#include "Image_Class.h"
using namespace std;


//Ahmed Nasser's Filters (1,5,9,15):

template <typename FilterFunc, typename... Args>
void processAndSaveImage(const string& inputPath, FilterFunc filter, const string& outputPath, Args... args)
{
    try {
        Image img(inputPath);
        filter(img, args...);
        img.saveImage(outputPath);
    }
    catch (const exception& e) {
        cout << " error " << endl;
    }
}

// Filter 1: Grayscale Conversion
void applyGrayscale(Image& img) {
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

// Filter 5 : Flip 
void flipImage(Image& img, bool horizontal = true) {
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

// Filter 9: Merge Images 
void mergeImages(Image& img1, const string& secondImagePath) {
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

// Filter 13 : Natural sunlight
void applySunlightFix(Image& img) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {

            img(i, j, 0) = min(255, img(i, j, 0) + 40);
            img(i, j, 1) = min(255, img(i, j, 1) + 30);
            img(i, j, 2) = max(0, img(i, j, 2) - 20);

        }
    }
}



//Khaled Amr's Filters (2,6,10,14):

// Filter 2 : Black and White
void applyBlackAndWhite(Image& img)
{
    cout << "Applying Black & White Filter....\n";

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            int red = img(i, j, 0);
            int green = img(i, j, 1);
            int blue = img(i, j, 2);

            int gray = (red + green + blue) / 3;

            int bwValue;

            if (gray >= 128)
            {
                bwValue = 255;
            }
            else
            {
                bwValue = 0;
            }

            img(i, j, 0) = bwValue;
            img(i, j, 1) = bwValue;
            img(i, j, 2) = bwValue;
        }
    }
}

// Filter 6 : Rotate 
void applyRotateImage(Image& img)
{
    int degree;

    do
    {
        cout << "--- Rotate Image Filter ---\n";
        cout << "1. Rotate 90 Degrees\n";
        cout << "2. Rotate 180 Degrees\n";
        cout << "3. Rotate 270 Degrees\n";
        cout << "-----------------------\n";
        cout << "Choice (1, 2, or 3): ";

        cin >> degree;

    } while (degree < 1 || degree > 3);


    int times = degree;


    for (int t = 0; t < times; t++)
    {
        Image result(img.height, img.width);

        for (int i = 0; i < img.width; i++)
        {
            for (int j = 0; j < img.height; j++)
            {
                int newX = img.height - 1 - j;
                int newY = i;

                result(newX, newY, 0) = img(i, j, 0);
                result(newX, newY, 1) = img(i, j, 1);
                result(newX, newY, 2) = img(i, j, 2);
            }
        }

        img = result;
    }
}

// Filter 10 : Detect Images 
void applyDetectImages(Image& img)
{
    cout << "Applying Detect Images Filter....\n";

    Image result(img.width, img.height);

    for (int i = 0; i < img.width - 1; i++)
    {
        for (int j = 0; j < img.height - 1; j++)
        {
            int current =
                (img(i, j, 0) +
                    img(i, j, 1) +
                    img(i, j, 2)) / 3;

            int right =
                (img(i + 1, j, 0) +
                    img(i + 1, j, 1) +
                    img(i + 1, j, 2)) / 3;

            int down =
                (img(i, j + 1, 0) +
                    img(i, j + 1, 1) +
                    img(i, j + 1, 2)) / 3;


            int color = 0;

            if (abs(current - right) > 30 ||
                abs(current - down) > 30)
            {
                color = 255;
            }


            result(i, j, 0) = color;
            result(i, j, 1) = color;
            result(i, j, 2) = color;
        }
    }

    img = result;
}

// Filter 14 : Old TV
void applyOldTV(Image& img)
{
    cout << "Applying Old TV Filter....\n";

    srand(time(0));

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            int red = img(i, j, 0);
            int green = img(i, j, 1);
            int blue = img(i, j, 2);

            int gray = (red + green + blue) / 3;


            int noise = rand() % 61 - 30;

            int value = gray + noise;

            if (value < 0)
            {
                value = 0;
            }

            if (value > 255)
            {
                value = 255;
            }


            img(i, j, 0) = value;
            img(i, j, 1) = value;
            img(i, j, 2) = value;
        }
    }


    for (int j = 0; j < img.height; j += 4)
    {
        for (int i = 0; i < img.width; i++)
        {
            img(i, j, 0) = img(i, j, 0) * 0.6;
            img(i, j, 1) = img(i, j, 1) * 0.6;
            img(i, j, 2) = img(i, j, 2) * 0.6;
        }
    }
}



//Zeyad Mohammed's Filters (3,7,11,15):

// Filter 3 : Invert
void applyInvertFilter(Image& img)
{
   

    cout << "\nApplying Invert Filter....\n";
    

    for (int y = 0; y < img.height; y++)
    {
        for (int x = 0; x < img.width; x++)
        {
            img(x, y, 0) = 255 - img(x, y, 0);
            img(x, y, 1) = 255 - img(x, y, 1);
            img(x, y, 2) = 255 - img(x, y, 2);
        }
    }

   
}

// Filter 7 : Darken and Lighten
void applyDarkenLightenFilter(Image& img)
{
    int choice;
    cout << "\n--- Darken and Lighten Filter ---\n";
    cout << "1. Lighten Image (50%)\n";
    cout << "2. Darken Image (50%)\n";
    cout << "Choice (1 or 2): ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice! Returning to menu.\n";
        return;
    }

    int pix;

    for (int i = 0; i < img.width;i++)
    {
        for (int j = 0; j < img.height;j++)
        {
            for (int c = 0; c < 3; ++c)
            {
                pix = img(i, j, c);

                if (choice == 1)
                {
                    
                    img(i, j, c) = pix + (255 - pix) * 0.5;
                }
                else if (choice == 2)
                {
                   
                    img(i, j, c) = pix * 0.5;
                }
            }
        }
    }
}

// FIlter 11 : Crop image
void applyCropFilter(Image& img) {
    int x, y, w, h;

    cout << "\n--- Crop Filter ---\n";
    cout << "Enter starting point (x*y) for the upper left corner: \n";
    cout << "Enter x: ";
    cin >> x ;
    cout << "Enter y: ";
    cin >> y;
    cout << "Enter dimensions to crop (Width*Height): \n";
    cout << "Enter w: ";
    cin >> w;
    cout << "Enter h: ";
    cin >> h;   

    if (x < 0 || y < 0 || w <= 0 || h <= 0 || x + w > img.width || y + h > img.height) 
    {
        cout << "Invalid input! The crop area exceeds image boundaries.\n";
        return;
    }

    Image croppedImg(w, h);

    for (int i = 0; i < w;i++)
    {
        for (int j = 0; j < h;j++)
        {
            for (int c = 0; c < 3;c++)
            {
                croppedImg(i, j , c) = img(x + i, y + j, c);
            }
        }
    }

    img = croppedImg;

}

// FIlter 15 : Purple filter
void applyPurpleFilter(Image& img)
{
    cout << "\nApplying Purple Filter......\n";

    for (int i = 0; i < img.width;i++)
    {
        for (int j = 0; j < img.height;j++)
        {
            int r = img(i, j, 0);
            int g = img(i, j, 1);
            int b = img(i, j, 2);

            img(i, j, 0) = min(255, (int)(r * 1.1)); 
            img(i, j, 1) = (int)(g * 0.5); 
            img(i, j, 2) = min(255, (int)(b * 1.1)); 
        }
    }

}



//Amr Emad's Filters (4,8,12,16):

//Filter 4 : Adding Frame
void applyFrameFilter(Image& img)
{
    int frameType, colorChoice;

    int r = 255, g = 255, b = 255;

    do
    {
        cout << "--> Choose Frame Type:\n";
        cout << "1. Simple Frame\n";
        cout << "2. Fancy Frame\n\n";
        cout << "Choice(1,2): ";
        cin >> frameType;
        cout << "-----------------------\n";
    } while (frameType != 1 && frameType != 2);

    do {
        cout << "Choose Frame Color:\n";
        cout << "1. White\n2. Red\n3. Blue\n4. Green\n5. Yellow\n6. Black\n\n";
        cout << "Choice:(1,2,3,4,5,6): ";
        cin >> colorChoice;
    } while (colorChoice < 1 || colorChoice>6);

    if (colorChoice == 1) { r = 255; g = 255; b = 255; }
    else if (colorChoice == 2) { r = 255; g = 0; b = 0; }
    else if (colorChoice == 3) { r = 0; g = 0; b = 255; }
    else if (colorChoice == 4) { r = 0; g = 255; b = 0; }
    else if (colorChoice == 5) { r = 255; g = 255; b = 0; }
    else { r = 0; g = 0; b = 0; }



    int frameSize = 15;

    for (int i = 0; i < img.width;i++)
    {

        for (int j = 0; j < img.height;j++)
        {


            int distToX = min(i, img.width - 1 - i);
            int distToY = min(j, img.height - 1 - j);
            int dist = min(distToX, distToY);

            if (frameType == 1)
            {
                if (dist < frameSize)
                {
                    img(i, j, 0) = r;
                    img(i, j, 1) = g;
                    img(i, j, 2) = b;
                }
            }

            else if (frameType == 2)
            {
                if (dist < frameSize)
                {
                    img(i, j, 0) = r;
                    img(i, j, 1) = g;
                    img(i, j, 2) = b;
                }

                else if (dist >= frameSize + 5 && dist < frameSize + 10)
                {
                    img(i, j, 0) = r;
                    img(i, j, 1) = g;
                    img(i, j, 2) = b;
                }
            }
        }
    }
}

//Filter 8 : Resize
void applyResizeFilter(Image& img)
{

    int choice;

    int newWidth = img.width, newHeight = img.height;

    do {
        cout << "--> Choose Resize Method:\n\n";
        cout << "1. Enter New Dimensions (Width x Height)\n";
        cout << "2. Enter a Percentage Ratio (0%--->100%)\n\n";
        cout << "Choice (1 or 2): ";
        cin >> choice;
    } while (choice != 1 && choice != 2);


    if (choice == 1)
    {
        cout << "-----------------------\n";

        cout << "-> Enter New Width: ";
        cin >> newWidth;
        cout << "--> Enter New Height: ";
        cin >> newHeight;
    }

    else if (choice == 2)
    {
        float percentage;
        cout << "-----------------------\n";
        cout << "Enter Percentage From 0 To 100: ";
        cin >> percentage;

        float ratio = percentage / 100.0f;

        newWidth = (int)round(img.width * ratio);
        newHeight = (int)round(img.height * ratio);
    }


    if (newWidth <= 0 || newHeight <= 0)
    {
        cout << "Invalid Dimensions!\n";
        return;
    }

    Image resizedImg(newWidth, newHeight);

    float x_ratio = (float)img.width / newWidth;
    float y_ratio = (float)img.height / newHeight;


    for (int i = 0; i < newWidth;i++)
    {
        for (int j = 0; j < newHeight;j++)
        {
            int orig_x = (int)round(i * x_ratio);
            int orig_y = (int)round(j * y_ratio);

            for (int k = 0; k < 3;k++)
            {
                resizedImg(i, j, k) = img(orig_x, orig_y, k);
            }
        }
    }

    img = resizedImg;
}

//Filter 12 : Blur filter
void applyBlurFilter(Image& img) {
    int choice;

    int blurLevel = 1;

    do {
        cout << "--- Blur Filter ---\n";
        cout << "--> Choose blur strength:\n";
        cout << "1. Light Blur (10%)\n";
        cout << "2. Medium Blur (50%)\n";
        cout << "3. Strong Blur (100%)\n";
        cout << "-----------------------\n";
        cout << "Choice (1, 2, or 3): ";
        cin >> choice;
    } while (choice < 1 || choice > 3);

    if (choice == 1) blurLevel = 1;
    else if (choice == 2) blurLevel = 3;
    else if (choice == 3) blurLevel = 5;

    Image tempImg(img.width, img.height);

    for (int i = 0; i < img.width;i++)
    {
        for (int j = 0; j < img.height;j++)
        {

            int sumR = 0, sumG = 0, sumB = 0;

            int count = 0;

            for (int x = -blurLevel; x <= blurLevel;x++)
            {
                for (int y = -blurLevel; y <= blurLevel;y++)
                {

                    int nx = i + x;
                    int ny = j + y;

                    if (nx >= 0 && nx < img.width && ny >= 0 && ny < img.height) {
                        sumR += img(nx, ny, 0);
                        sumG += img(nx, ny, 1);
                        sumB += img(nx, ny, 2);
                        count++;
                    }
                }
            }

            tempImg(i, j, 0) = sumR / count;
            tempImg(i, j, 1) = sumG / count;
            tempImg(i, j, 2) = sumB / count;
        }
    }

    img = tempImg;

}

//Filter 16 : Infrared filter
void applyInfraredFilter(Image& img) {
    cout << "Applying Infrared Filter....\n";

    for (int i = 0; i < img.width; ++i)
    {
        for (int j = 0; j < img.height; ++j)
        {

            int currentG = img(i, j, 1);
            int currentB = img(i, j, 2);

            img(i, j, 0) = 255;
            img(i, j, 1) = 255 - currentG;
            img(i, j, 2) = 255 - currentB;
        }
    }

}


int main()
{
    string filename;

    cout << "Welcome to Baby Photoshop!\n";
    cout << "Please Enter The Image Filename To Load (e.g --> luffy.jpg): \n";
    cin >> filename;

    Image img(filename);

    bool isModified = false;
    int choice;

    do {
        cout << "\n--- Image Processing Menu ---\n";
        cout << "1. Apply Grayscale Conversion Filter\n";
        cout << "2. Apply Black and White Filter\n";
        cout << "3. Apply Invert Image Filter\n";
        cout << "4. Apply Adding Frame Filter\n";

        cout << "5. Apply Flip Image Filter\n";
        cout << "6. Apply Rotate Image Filter\n";
        cout << "7. Apply Darken and Lighten Image Filter\n";
        cout << "8. Apply Resizing Image Filter\n";

        cout << "9. Apply Merge Images Filter\n";
        cout << "10. Apply Detect Image Filter\n";
        cout << "11. Apply Crop Image Filter\n";
        cout << "12. Apply Blur Filter\n";

        cout << "13. Apply Natural sunlight Filter\n";
        cout << "14. Apply Old TV Filter\n";
        cout << "15. Apply Purple Image Filter\n";
        cout << "16. Apply Infrared Image Filter\n";
        cout << "      ----------------       \n";
        cout << "17. Save The Modified Image\n";
        cout << "18. Load a New Image\n";
        cout << "0. Exit\n";
        cout << "-------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            applyGrayscale(img);
            cout << "------------------------\n";
            cout << "Grayscale Conversion filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 2)
        {
            applyBlackAndWhite(img);
            cout << "------------------------\n";
            cout << "Black and White filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 3)
        {
            applyInvertFilter(img);
            cout << "------------------------\n";
            cout << "Invert Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 4)
        {
            applyFrameFilter(img);
            cout << "------------------------\n";
            cout << "Adding Frame filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 5)
        {
            flipImage(img);
            cout << "------------------------\n";
            cout << "Flip Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 6)
        {
            applyRotateImage(img);
            cout << "------------------------\n";
            cout << "Rotate Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 7)
        {
            applyDarkenLightenFilter(img);
            cout << "------------------------\n";
            cout << "DarkenLighten Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 8)
        {
            applyResizeFilter(img);
            cout << "------------------------\n";
            cout << "Resizing Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 9)
        {
            string secondFilename;
            cout << "Enter the filename of the second image to merge (e.g --> zoro.jpg): \n";
            cin >> secondFilename;
            mergeImages(img, secondFilename);

            cout << "------------------------\n";
            cout << "Merge Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 10)
        {
            applyDetectImages(img);
            cout << "------------------------\n";
            cout << "Detect Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 11)
        {
            applyCropFilter(img);
            cout << "------------------------\n";
            cout << "Crop Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 12)
        {
            applyBlurFilter(img);
            cout << "------------------------\n";
            cout << "Blur filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 13)
        {
           applySunlightFix(img); 
            cout << "------------------------\n";
            cout << "Natural sunlight filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 14)
        {
            applyOldTV(img);
            cout << "------------------------\n";
            cout << "Old TV filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 15)
        {
            applyPurpleFilter(img);
            cout << "------------------------\n";
            cout << "Purple Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 16)
        {
            applyInfraredFilter(img);
            cout << "------------------------\n";
            cout << "Infrared Image filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }

        else if (choice == 17)
        {

            string newName;
            cout << "Enter New Image Name With Extension To Save ( .jpg, .png,.... e.g --> new_luffy.jpg ): ";
            cin >> newName;

            img.saveImage(newName);
            cout << "------------------------\n";
            cout << "Image saved successfully!\n";
            cout << "------------------------\n";

            isModified = false;
        }

        else if (choice == 18)
        {
            if (isModified == true)
            {
                char saveChoice;

                cout << "You have Unsaved Changes! Do you want to save them first? (y/n): ";
                cin >> saveChoice;

                if (saveChoice == 'y' || saveChoice == 'Y')
                {
                    string newName;
                    cout << "Enter New Image Name With Extension To Save: ";
                    cin >> newName;
                    img.saveImage(newName);
                }
            }

            else
            {
                cout << "Enter New Image Filename To Load: ";
                cin >> filename;
                img.loadNewImage(filename);
                isModified = false;

            }
        }

    } while (choice != 0);


    if (isModified == true)
    {
        char saveChoice;

        cout << "\nWait! You have unsaved changes before exiting. Save them? (y/n): ";
        cin >> saveChoice;

        if (saveChoice == 'y' || saveChoice == 'Y')
        {
            string newName;
            cout << "Enter New Image Name With Extension To Save: ";
            cin >> newName;
            img.saveImage(newName);
            cout << "Image Saved Successfully!\n";
        }
    }

    cout << "Thank you for using Baby Photoshop. Goodbye!\n";
    return 0;
}