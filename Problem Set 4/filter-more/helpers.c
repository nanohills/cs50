#include "helpers.h"
#include <stdio.h>
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            RGBTRIPLE pixel = image[i][j];
            BYTE average = round((pixel.rgbtBlue + pixel.rgbtGreen + pixel.rgbtRed) / 3.0);
            image[i][j].rgbtBlue = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtRed = average;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE ogImage[height][width];

    // make a copy of the image
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            ogImage[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // swap pixels
            image[i][j] = ogImage[i][width - j - 1];
            image[i][width - j - 1] = ogImage[i][j];
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // make a copy of the original image
    RGBTRIPLE ogImage[height][width];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            ogImage[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            LONG redSum = 0x00;
            LONG greenSum = 0x00;
            LONG blueSum = 0x00;

            float count = 0;
            for (int m = -1; m <= 1; m++) {
                for (int n = -1; n <= 1; n++) {
                    int x = i + m;
                    int y = j + n;

                    // when pixel in a corner or edge
                    if (x < 0 || y < 0 || x >= height || y >= width) {
                        continue;
                    }

                    RGBTRIPLE pixel = ogImage[x][y];
                    redSum += pixel.rgbtRed;
                    greenSum += pixel.rgbtGreen;
                    blueSum += pixel.rgbtBlue;
                    count++;
                }
            }

            // average of the surrounding pixels
            image[i][j].rgbtRed = round(redSum / count);
            image[i][j].rgbtBlue = round(blueSum / count);
            image[i][j].rgbtGreen = round(greenSum / count);

        }
    }

    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // make a copy of the original image
    RGBTRIPLE ogImage[height][width];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            ogImage[i][j] = image[i][j];
        }
    }

    const int KERNEL_GX[9] = {
        -1, 0, 1,
        -2, 0, 2,
        -1, 0, 1
    };

    const int KERNEL_GY[9] = {
        -1, -2, -1,
         0,  0,  0,
         1,  2,  1
    };

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            int position = 0;

            int Gx_red = 0;
            int Gx_green = 0;
            int Gx_blue = 0;
            int Gy_red = 0;
            int Gy_green = 0;
            int Gy_blue = 0;

            for (int m = -1; m <= 1; m++) {
                for (int n = -1; n <= 1; n++) {
                    int x = i + m;
                    int y = j + n;

                    // when pixel in a corner or edge
                    if (x < 0 || y < 0 || x >= height || y >= width) {
                        position++;
                        continue;
                    }

                    RGBTRIPLE pixel = ogImage[x][y];
                    Gx_red += pixel.rgbtRed * KERNEL_GX[position];
                    Gx_green += pixel.rgbtGreen * KERNEL_GX[position];
                    Gx_blue += pixel.rgbtBlue * KERNEL_GX[position];
                    Gy_red += pixel.rgbtRed * KERNEL_GY[position];
                    Gy_green += pixel.rgbtGreen * KERNEL_GY[position];
                    Gy_blue += pixel.rgbtBlue * KERNEL_GY[position];


                    position++;
                }
            }

            int red = round(sqrt(pow(Gx_red, 2) + pow(Gy_red, 2)));
            int green = round(sqrt(pow(Gx_green, 2) + pow(Gy_green, 2)));
            int blue = round(sqrt(pow(Gx_blue, 2) + pow(Gy_blue, 2)));

            red = red > 255 ? 255 : red;
            green = green > 255 ? 255 : green;
            blue = blue > 255 ? 255 : blue;

            image[i][j].rgbtRed = red;
            image[i][j].rgbtGreen = green;
            image[i][j].rgbtBlue = blue;
        }
    }
    return;
}

