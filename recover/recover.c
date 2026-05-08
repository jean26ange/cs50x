#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open %s.\n", argv[1]);
        return 1;
    }

    // Create a buffer for a block of data
    uint8_t buffer[512];

    // Initialization of index for the ###.jpg
    int n = 0;

    // Create a file img
    FILE *img = NULL;

    // While there's still data left to read from the memory card
    while (fread(buffer, sizeof(uint8_t), 512, card) == 512)
    {
        // Check start new JPEG
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // If we are already writing to a file, close it
            if (img != NULL)
            {
                fclose(img);
            }

            // Create a new JPEG file
            char filename[8];
            sprintf(filename, "%03i.jpg", n);
            img = fopen(filename, "w");
            if (img == NULL)
            {
                printf("Could not open %s.\n", filename);
                fclose(card);
                return 1;
            }

            // Writing into the new file
            fwrite(buffer, sizeof(uint8_t), 512, img);

            // Pass to following file name
            n++;
        }
        else
        {
            // If an image file is currently open, write to it
            if (img != NULL)
            {
                fwrite(buffer, sizeof(uint8_t), 512, img);
            }
        }
    }

    // Closing any remaining files
    fclose(img);
    fclose(card);

    return 0;
}
