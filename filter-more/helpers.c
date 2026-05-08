#include <math.h>

#include "helpers.h"

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop for each pixel
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
        {
            // Calculate average value for rgbt
            int average =
                round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtRed = average;
        }

    return;
}

// Swap equivalents bytes for reflect function
void swap(BYTE *x, BYTE *y)
{
    BYTE z = *x;
    *x = *y;
    *y = z;

    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
        for (int j = 0, k = width - 1; j < (width / 2); j++)
        {
            swap(&image[i][j].rgbtBlue, &image[i][k].rgbtBlue);
            swap(&image[i][j].rgbtGreen, &image[i][k].rgbtGreen);
            swap(&image[i][j].rgbtRed, &image[i][k].rgbtRed);
            k--;
        }

    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a temporary image to store the blurred results
    RGBTRIPLE temp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int averages[3] = {0};
            int count = 0;

            // Loop for neighbor pixel about main pixel
            for (int k = -1; k < 2; k++)
            {
                for (int l = -1; l < 2; l++)
                {
                    int neighbor_i = i + k, neighbor_j = j + l;

                    // Verify if indices are valids
                    if (neighbor_i > -1 && neighbor_i < height && neighbor_j > -1 &&
                        neighbor_j < width)
                    {
                        averages[0] += round(image[neighbor_i][neighbor_j].rgbtBlue);
                        averages[1] += round(image[neighbor_i][neighbor_j].rgbtGreen);
                        averages[2] += round(image[neighbor_i][neighbor_j].rgbtRed);
                        count++;
                    }
                }
            }

            temp[i][j].rgbtBlue = round(averages[0] / (float) count);
            temp[i][j].rgbtGreen = round(averages[1] / (float) count);
            temp[i][j].rgbtRed = round(averages[2] / (float) count);
        }
    }

    // Copy the blurred image back to the original image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temp[i][j];
        }
    }

    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a temporary image to store the blurred results
    RGBTRIPLE temp[height][width];

    // Gx and Gy array 2D  (Sobel Operator)
    int gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    // Table of clamp values to [0, 255]
    long clamp[3];

    // Loop for each pixel
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sum_gx[3] = {0}, sum_gy[3] = {0};

            for (int k = -1; k < 2; k++)
            {
                for (int l = -1; l < 2; l++)
                {
                    int neighbor_i = i + k, neighbor_j = j + l;

                    if (neighbor_i > -1 && neighbor_i < height && neighbor_j > -1 &&
                        neighbor_j < width)
                    {
                        sum_gx[0] +=
                            round(image[neighbor_i][neighbor_j].rgbtBlue * gx[k + 1][l + 1]);
                        sum_gy[0] +=
                            round(image[neighbor_i][neighbor_j].rgbtBlue * gy[k + 1][l + 1]);
                        sum_gx[1] +=
                            round(image[neighbor_i][neighbor_j].rgbtGreen * gx[k + 1][l + 1]);
                        sum_gy[1] +=
                            round(image[neighbor_i][neighbor_j].rgbtGreen * gy[k + 1][l + 1]);
                        sum_gx[2] +=
                            round(image[neighbor_i][neighbor_j].rgbtRed * gx[k + 1][l + 1]);
                        sum_gy[2] +=
                            round(image[neighbor_i][neighbor_j].rgbtRed * gy[k + 1][l + 1]);
                    }
                }
            }

            clamp[0] = round(sqrt((sum_gx[0] * sum_gx[0]) + (sum_gy[0] * sum_gy[0])));
            clamp[1] = round(sqrt((sum_gx[1] * sum_gx[1]) + (sum_gy[1] * sum_gy[1])));
            clamp[2] = round(sqrt((sum_gx[2] * sum_gx[2]) + (sum_gy[2] * sum_gy[2])));

            // Clamp values to [0, 255]
            temp[i][j].rgbtBlue = (clamp[0] > 255) ? 255 : clamp[0];
            temp[i][j].rgbtGreen = (clamp[1] > 255) ? 255 : clamp[1];
            temp[i][j].rgbtRed = (clamp[2] > 255) ? 255 : clamp[2];
        }
    }

    // Copy the edged image back to the original image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temp[i][j];
        }
    }

    return;
}
