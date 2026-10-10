// Filter 3: Invert
void applyInvertFilter(Image& img)
{
    cout << "\nApplying Invert Filter...\n";

    for (int y = 0; y < img.height; y++)
    {
        for (int x = 0; x < img.width; x++)
        {
            for (int c = 0; c < 3; c++)
                img(x, y, c) = 255 - img(x, y, c);
        }
    }
}


// Filter 5: Flip
void applyFlipFilter(Image& img)
{
    int choice;

    cout << "\n1- Horizontal, 2- Vertical: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice.\n";
        return;
    }

    for (int y = 0; y < img.height; y++)
    {
        for (int x = 0; x < img.width; x++)
        {
            int otherX = x;
            int otherY = y;

            if (choice == 1)
                otherX = img.width - 1 - x;
            else
                otherY = img.height - 1 - y;

            if ((choice == 1 && x < img.width / 2) ||
                (choice == 2 && y < img.height / 2))
            {
                for (int c = 0; c < 3; c++)
                {
                    int temp = img(x, y, c);
                    img(x, y, c) = img(otherX, otherY, c);
                    img(otherX, otherY, c) = temp;
                }
            }
        }
    }
}


// Filter 11: Crop
void applyCropFilter(Image& img)
{
    int x, y, w, h;

    cout << "\n--- Crop Filter ---\n";
    cout << "Enter starting point (x y): ";
    cin >> x >> y;

    cout << "Enter crop width and height: ";
    cin >> w >> h;

    if (x < 0 || y < 0 || w <= 0 || h <= 0 ||
        x >= img.width || y >= img.height ||
        w > img.width - x || h > img.height - y)
    {
        cout << "Invalid crop area.\n";
        return;
    }

    Image croppedImg(w, h);

    for (int i = 0; i < w; i++)
    {
        for (int j = 0; j < h; j++)
        {
            for (int c = 0; c < 3; c++)
                croppedImg(i, j, c) = img(x + i, y + j, c);
        }
    }

    img = croppedImg;
}


// Filter 15: Purple
void applyPurpleFilter(Image& img)
{
    cout << "\n--- Applying Purple Filter ---\n";

    for (int y = 0; y < img.height; y++)
    {
        for (int x = 0; x < img.width; x++)
        {
            int r = img(x, y, 0);
            int g = img(x, y, 1);
            int b = img(x, y, 2);

            img(x, y, 0) = (r * 1.1 > 255) ? 255 : r * 1.1;
            img(x, y, 1) = g * 0.5;
            img(x, y, 2) = (b * 1.1 > 255) ? 255 : b * 1.1;
        }
    }
}