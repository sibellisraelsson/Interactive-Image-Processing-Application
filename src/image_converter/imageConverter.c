/*
* Author: Matilda Skjönsberg
*
* Converts a color image to grayscale, resize it if nessecary
* and generates a header file containing pixel values. 
*
* Using libraries stb_image.h and stb_image_write.h.
*/

#include <stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int src_width;
int src_height;
int channels;
int const MAXLENGTH = 1280;

/* Takes a pixel's 3 RGB values and returns one corresponding grayscale uint8_t */ 
uint8_t to_gray(const uint8_t *image, int x, int y)
{
    int rgb_index = (y * src_width + x) * 3;
    uint8_t R = image[rgb_index];
    uint8_t G = image[rgb_index + 1];
    uint8_t B = image[rgb_index + 2];

    uint8_t gray = 0.299 * R + 0.587 * G + 0.114 * B;

    return gray;
}

/* Takes an RGB array and returns a grayscale array of that image*/
uint8_t *grayscale(const uint8_t *image)
{
    uint8_t *gray_image = malloc(src_width * src_height * sizeof(uint8_t));

    if (gray_image == NULL)
    {
        printf("Could not allocate memory\n");
        return NULL;
    }

    for (int x = 0; x < src_width; x++)
    {
        for (int y = 0; y < src_height; y++)
        {
            gray_image[y * src_width + x] = to_gray(image, x, y);
        }
    }
    return gray_image;
}

/* Returns resized hight */
int get_height()
{
    float scale_x = (float)MAXLENGTH / src_width;
    float scale_y = (float)MAXLENGTH / src_height;

    float scale = (scale_x < scale_y) ? scale_x : scale_y;

    return src_height * scale;
}

/* Returns resized width */
int get_width()
{
    float scale_x = (float)MAXLENGTH / src_width;
    float scale_y = (float)MAXLENGTH / src_height;

    float scale = (scale_x < scale_y) ? scale_x : scale_y;

    return src_width * scale;
}

/* Returns corresponding pixel X from original image */
int get_src_x(int x)
{
    return x * src_width / get_width();
}

/* Returns corresponding pixel Y from original image */
int get_src_y(int y)
{
    return y * src_height / get_height();
}

/* Takes grayscale image and returns a compressed version */
uint8_t *rescale(const uint8_t *image)
{
    int new_height = get_height();
    int new_width = get_width();

    uint8_t *resized_image =
        malloc(new_width * new_height * sizeof(uint8_t));

    if (resized_image == NULL)
    {
        printf("Could not allocate memory\n");
        return NULL;
    }

    for (int x = 0; x < new_width; x++)
    {
        for (int y = 0; y < new_height; y++)
        {
            resized_image[y * new_width + x] = image[get_src_y(y) * src_width + get_src_x(x)];
        }
    }
    return resized_image;
}

/* Creates a header file containing pixel values and correct dimension */
void create_image_data(const uint8_t *image, int height, int width)
{
    FILE *hFile = fopen("image_data.h", "w");

    if (hFile == NULL)
    {
        printf("hfile is NULL\n");
        return;
    }

    fprintf(hFile, "#include <stdint.h>\n");
    fprintf(hFile, "#define HEIGHT %d\n", height);
    fprintf(hFile, "#define WIDTH %d\n", width);

    fprintf(hFile, "uint8_t image_data[%d] = {\n", width * height);

    for (int i = 0; i < (width * height) - 1; i++)
    {
        fprintf(hFile, "%u,\n", image[i]);
    }

    fprintf(hFile, "%u};\n", image[(width * height) - 1]);

    fclose(hFile);
}

/* Loads, convers and export an image */
int main(void)
{

    int final_width, final_height;
    uint8_t *image_to_save;
    uint8_t *gray_image;

    /* Load image with stbi library */
    unsigned char *image = stbi_load(
        "forest.jpg",
        &src_width,
        &src_height,
        &channels,
        3);

    if (image == NULL)
    {
        printf("Could not load image\n");
        return 1;
    }

    /* Turns pixel array into a grayscaled pixel array */
    gray_image = grayscale(image);

    if (gray_image == NULL)
    {
        printf("grayscale conversion failed\n");
        stbi_image_free(image);
        return 1;
    }

    /* Compresses pixel array if too large */
    if (src_height > MAXLENGTH || src_width > MAXLENGTH)
    {
        image_to_save = rescale(gray_image);
        final_height = get_height();
        final_width = get_width();

        if (image_to_save == NULL)
        {
            printf("Rescaling failed\n");

            free(image_to_save);
            free(gray_image);
            stbi_image_free(image);

            return 1;
        }
    }
    else
    {
        final_height = src_height;
        final_width = src_width;
        image_to_save = gray_image;
    }

    /* Creates an .h file with the pixel array and variables HEIGHT, WIDTH */
    create_image_data(image_to_save, final_height, final_width);

    /* Test conversion */
    int success = stbi_write_png(
        "test.png",
        final_width,
        final_height,
        1,
        image_to_save,
        final_width);

    if (success == 0)
    {
        printf("Could not save file\n");
    }
    else
    {
        printf("Image was saved as test.png\n");
    }
    /* end of test */ 

    stbi_image_free(image);
    free(image_to_save);

    return 0;
}