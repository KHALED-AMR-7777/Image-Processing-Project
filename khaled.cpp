#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include "Image_Class.h"

using namespace std;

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

void applyOldTV(Image& img)
{
    cout << "Applying Old TV (Den Den Mushi) Filter....\n";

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

int main()
{
    string filename;

    cout << "Welcome to Khaled Image Processor!\n";

    cout << "Please Enter The Image Filename To Load "
         << "(e.g-->luffy.jpg): ";

    cin >> filename;


    Image img(filename);

    bool isModified = false;

    int choice;


    do
    {
        cout << "\n--- Khaled Image Processing Menu ---\n";

        cout << "1. Apply Black & White Filter\n";
        cout << "2. Apply Rotate Image Filter\n";
        cout << "3. Apply Detect Images Filter\n";
        cout << "4. Apply Old TV (Den Den Mushi) Filter\n";

        cout << "      ----------------       \n";

        cout << "5. Save The Modified Image\n";
        cout << "6. Load a New Image\n";

        cout << "0. Exit\n";

        cout << "-------------------------------\n";

        cout << "Enter your choice: ";

        cin >> choice;


       

        if (choice == 1)
        {
            applyBlackAndWhite(img);

            cout << "------------------------\n";
            cout << "Black & White filter applied.\n";
            cout << "------------------------\n";

            isModified = true;
        }       

        else if (choice == 2)
        {
            applyRotateImage(img);

            cout << "------------------------\n";
            cout << "Rotate filter applied.\n";
            cout << "------------------------\n";

            isModified = true;
        }

        else if (choice == 3)
        {
            applyDetectImages(img);

            cout << "------------------------\n";
            cout << "Detect Images filter applied.\n";
            cout << "------------------------\n";

            isModified = true;
        }

        else if (choice == 4)
        {
            applyOldTV(img);

            cout << "------------------------\n";
            cout << "Old TV filter applied.\n";
            cout << "------------------------\n";

            isModified = true;
        } 

        else if (choice == 5)
        {
            string newName;

            cout << "Enter New Image Name With Extension To Save "
                 << "(e.g-->new_luffy.jpg): ";

            cin >> newName;

            img.saveImage(newName);

            cout << "------------------------\n";
            cout << "Image saved successfully!\n";
            cout << "------------------------\n";

            isModified = false;
        }

        else if (choice == 6)
        {
            if (isModified == true)
            {
                char saveChoice;

                cout << "You have Unsaved Changes! "
                     << "Do you want to save them first? (y/n): ";

                cin >> saveChoice;


                if (saveChoice == 'y' || saveChoice == 'Y')
                {
                    string newName;

                    cout << "Enter New Image Name With Extension To Save: ";

                    cin >> newName;

                    img.saveImage(newName);

                    isModified = false;
                }
            }


            cout << "Enter New Image Filename To Load: ";

            cin >> filename;

            img.loadNewImage(filename);

            isModified = false;
        }

    } while (choice != 0);

    if (isModified == true)
    {
        char saveChoice;

        cout << "\nWait! You have unsaved changes before exiting. "
             << "Save them? (y/n): ";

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


    cout << "Thank you for using Khaled Image Processor. Goodbye!\n";

    return 0;
}