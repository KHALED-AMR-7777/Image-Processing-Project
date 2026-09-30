

// FIlter11 Crop image
#include <iostream>
#include <string>
#include "Image_Class.h"

using namespace std;

int main()
{
    string inputName;

    cout << "Enter the image file name  ";
    cin >> inputName;

    try
    {
        Image image(inputName);

        int x, y, W, H;

        cout << "Enter the starting point x & y: ";
        cin >> x >> y;

        cout << "Enter crop width and height W H: ";
        cin >> W >> H;

        if (cin.fail())
        {
            cout << "Invalid input. Enter numbers only.\n";
            return 1;
        }

        if (x < 0 || y < 0 || W <= 0 || H <= 0 ||
            x >= image.width || y >= image.height ||
            W > image.width - x || H > image.height - y)
        {
            cout << "Invalid crop area. Make sure it is inside the image.\n";
            return 1;
        }

        Image croppedImage(W, H);

        for (int i = 0; i < W; ++i)
        {
            for (int j = 0; j < H; ++j)
            {
                for (int c = 0; c < 3; ++c)
                {
                    croppedImage(i, j, c) = image(x + i, y + j, c);
                }
            }
        }

        string outputName;
        cout << "Enter output file name  ";
        cin >> outputName;

        croppedImage.saveImage(outputName);

        cout << "Crop completed. Saved as " << outputName << '\n';
    }
    catch (const exception& e)
    {
        cout << "Could not load or save the image: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
//filter 15 
#include <iostream>
#include <string>
#include "Image_Class.h"

using namespace std;

int main()
{
    string inputName;

    cout << "Enter image file name: ";
    cin >> inputName;

    try
    {
        Image image(inputName);

        for (int i = 0; i < image.width; ++i)
        {
            for (int j = 0; j < image.height; ++j)
            {
                int red = image(i, j, 0);
                int green = image(i, j, 1);
                int blue = image(i, j, 2);

                red = red * 1.10 + 20;
                green = green * 0.75;
                blue = blue * 1.15 + 30;

                if (red > 255) red = 255;
                if (green > 255) green = 255;
                if (blue > 255) blue = 255;

                image(i, j, 0) = red;
                image(i, j, 1) = green;
                image(i, j, 2) = blue;
            }
        }

        string outputName;
        cout << "Enter output file name: ";
        cin >> outputName;

        image.saveImage(outputName);

        cout << "Purple filter completed!\n";
    }
    catch (...)
    {
        cout << "Error loading or saving the image.\n";
        return 1;
    }

    return 0;
}