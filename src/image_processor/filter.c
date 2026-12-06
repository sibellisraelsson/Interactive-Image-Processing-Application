/* 
* Author: Sibell Israelsson
*
* Implements four image processing filters. Allowing the
* kernelsizes 3x3 and 5x5. Each filter uses the function
* run_kernel to process the image.
*/

#include "kernel.h"
#include "filter.h"

/* Selects and applies a filter */
void choose_filter(
    const uint8_t *input,
    uint8_t *output,
    int height,
    int width,
    int filter,
    int kernel_size)
{
    /* Controll filternumber */
    if (filter < 1 || filter > 4) {
        return;
    }

    /* Controll kernel size */
    if (kernel_size != 3 && kernel_size != 5) {
        return;
    }

    /* Applies a selected filter */
    switch(filter) {
        case 1:
            box_blur(input, output, height, width, kernel_size);
            break;

        case 2:
            sharpen(input, output, height, width, kernel_size);
            break;
        
        case 3:
            gaussian_blur(input, output, height, width, kernel_size);
            break;
        
        case 4: 
            edge_detection(input, output, height, width, kernel_size);
            break;
        
        default:
            break;
    }
}

/* The image blurs by kerneloperations */
void box_blur(const uint8_t *input, uint8_t *output, int height, int width, int kernel_size)
{

    /* Checkar giltig kernel_size */
    if (kernel_size != 3 && kernel_size != 5)
    {
        return;
    }

    int scale_factor = kernel_size * kernel_size;

    int box_blur_kernel[25];

    for (int i = 0; i < kernel_size * kernel_size; i++)
    {
        box_blur_kernel[i] = 1;
    }

    run_kernel(input, output, height, width, box_blur_kernel, kernel_size, scale_factor, 0);
}

/* The image sharpens by kernel operations */
void sharpen(const uint8_t *input, uint8_t *output, int height, int width, int kernel_size)
{

    if (kernel_size == 3)
    {
        const int sharpen_kernel[9] = {
        0, -1, 0,
        -1, 5, -1,
        0, -1, 0};

        run_kernel(input, output, height, width, sharpen_kernel, 3, 1, 0);

    } else if (kernel_size == 5) {

        const int sharpen_kernel[25] = {
            0, 0, -1, 0, 0,
            0, -1, -2, -1, 0,
            -1, -2, 17, -2, -1,
            0, -1, -2, -1, 0,
            0, 0, -1, 0, 0};

        run_kernel(input, output, height, width, sharpen_kernel, 5, 1, 0);
    }
}

/* The image blurs following gaussian pattern by kernel perations */
void gaussian_blur(const uint8_t *input, uint8_t *output, int height, int width, int kernel_size)
{

    if (kernel_size == 3)
    {

        const int gaussian_kernel[9] = {
            1, 2, 1,
            2, 4, 2,
            1, 2, 1};

        run_kernel(input, output, height, width, gaussian_kernel, 3, 16, 0);
    }
    else if (kernel_size == 5)
    {

        const int gaussian_kernel[25] = {
            1, 4, 6, 4, 1,
            4, 16, 24, 16, 4,
            6, 24, 36, 24, 6,
            4, 16, 24, 16, 4,
            1, 4, 6, 4, 1};

        run_kernel(input, output, height, width, gaussian_kernel, 5, 256, 0);
    }
}

/* Changes in pixel intensity higlights edges */
void edge_detection(const uint8_t *input, uint8_t *output, int height, int width, int kernel_size)
{

    if (kernel_size == 3)
    {

        const int edge_detection_kernel[9] = {
            -1, -1, -1,
            -1, 8, -1,
            -1, -1, -1};

        run_kernel(input, output, height, width, edge_detection_kernel, 3, 1, 1);
    }
    else if (kernel_size == 5)
    {

        const int edge_detection_kernel[25] = {
            0, 0, -1, 0, 0,
            0, -1, -2, -1, 0,
            -1, -2, 16, -2, -1,
            0, -1, -2, -1, 0,
            0, 0, -1, 0, 0};

        run_kernel(input, output, height, width, edge_detection_kernel, 5, 1, 1);
    }
}