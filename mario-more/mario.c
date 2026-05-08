#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1 || height > 8);

    int spaces = height - 1;
    int hashes = 1;

    for (int i = 0; i < height; i++)
    {
        for (int j = spaces; j > 0; j--)
            printf(" ");

        for (int k = 0; k < hashes; k++)
            printf("#");

        for (int l = 0; l < 2; l++)
            printf(" ");

        for (int k = 0; k < hashes; k++)
            printf("#");

        spaces--;
        hashes++;

        printf("\n");
    }
}
