#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
#include "Image_Class.h"
using namespace std;

void applyFrameFilter(Image& img)
{
    int frameType,colorChoice;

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
    } while (colorChoice<1 || colorChoice>6);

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

void applyResizeFilter(Image& img) {

    int choice;

    int newWidth = img.width, newHeight = img.height;

    do {
        cout << "--> Choose Resize Method:\n\n";
        cout << "1. Enter New Dimensions (Width x Height)\n";
        cout << "2. Enter a Percentage Ratio (0%--->100%)\n\n";
        cout << "Choice (1 or 2): ";
        cin >> choice;
    } while (choice != 1 && choice != 2);


    if (choice == 1) {
        cout << "-----------------------\n";

        cout << "-> Enter New Width: ";
        cin >> newWidth;
        cout << "--> Enter New Height: ";
        cin >> newHeight;
    }

    else if (choice == 2) {
        float percentage;
        cout << "-----------------------\n";
        cout << "Enter Percentage From 0 To 100: ";
        cin >> percentage;

        float ratio = percentage / 100;

        newWidth = round(img.width * ratio);
        newHeight = round(img.height * ratio);
    }


    if (newWidth <= 0 || newHeight <= 0) {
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

            int orig_x = round(i * x_ratio);
            int orig_y = round(j * y_ratio);


            for (int k = 0; k < 3;k++) 
            {
                resizedImg(i, j, k) = img(orig_x, orig_y, k);
            }
        }
    }

    img = resizedImg;
}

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

int main() {
    string filename;

    cout << "Welcome to Omda Photoshop!\n";
    cout << "Please Enter The Image Filename To Load (e.g-->luffy.jpg): ";
    cin >> filename;

    Image img(filename);
    bool isModified = false; 
    int choice;

    do {
        cout << "\n--- Image Processing Menu ---\n";
        cout << "1. Apply Frame Filter\n";
        cout << "2. Apply Resize Filter\n";
        cout << "3. Apply Blur Filter\n";
        cout << "4. Apply Infrared Filter\n";
        cout << "      ----------------       \n";
        cout << "5. Save The Modified Image\n";
        cout << "6. Load a New Image\n";
        cout << "0. Exit\n";
        cout << "-------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            applyFrameFilter(img);
            cout << "------------------------\n";
            cout << "Frame filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 2) 
        {
            applyResizeFilter(img);
            cout << "------------------------\n";
            cout << "Resize filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 3) 
        {
            applyBlurFilter(img);
            cout << "------------------------\n";
            cout << "Blur filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 4) 
        {
            applyInfraredFilter(img);
            cout << "------------------------\n";
            cout << "Infrared filter applied.\n";
            cout << "------------------------\n";
            isModified = true;
        }
        else if (choice == 5) 
        {
            
            string newName;
            cout << "Enter New Image Name With Extension To Save (e.g-->new_luffy.jpg): ";
            cin >> newName;

            img.saveImage(newName);
            cout << "------------------------\n";
            cout << "Image saved successfully!\n";
            cout << "------------------------\n";

            isModified = false; 
        }
        else if (choice == 6)
        {
            if (isModified==true) 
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


    if (isModified==true)
    {
        char saveChoice;

        cout << "\nWait! You have unsaved changes before exiting. Save them? (y/n): ";
        cin >> saveChoice;

        if (saveChoice == 'y' || saveChoice == 'Y') {
            string newName;
            cout << "Enter New Image Name With Extension To Save: ";
            cin >> newName;
            img.saveImage(newName);
            cout << "Image Saved Successfully!\n";
        }
    }

    cout << "Thank you for using Omda Photoshop. Goodbye!\n";
    return 0;
}