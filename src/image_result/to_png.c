/*
* Author: Matilda Skjönsberg
*
* Reads and converts data from binary file to a PNG image.
*
* External library: stb_image_write.h.
*/
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "/home/s/k/skjo/Projekt/ImProcessor/image_data.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb-image_write.h"

/* Converting to PNG from binary image data. */
int main(void)
{
    uint8_t *image = malloc(WIDTH * HEIGHT * sizeof(uint8_t));

    FILE *image_file = fopen("/home/s/k/skjo/Projekt/Result/output.bin", "rb");
    if (file == NULL)
    {
        printf("Could not allocate memory\n");
        return 1;
    }

    fread(image, sizeof(uint8_t), WIDTH * HEIGHT, image_file);
    fclose(image_file);

    int success = stbi_write_png(
        "filtered_image.png",
        WIDTH,
        HEIGHT,
        1,
        image,
        WIDTH);

    if (success == 0)
    {
        printf("Could not create png\n");
        return 1;
    }
    else
    {
        printf("PNG creted succesfully\n");
    }

    return 0;
}