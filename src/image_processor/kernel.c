
#include "kernel.h"

// Funktion för att applicera en kernel som förflyttar sig över
// hela bilden och beräknar nya pixelvärden.

/* Applies a kernel that moves throughout the picture and calculates new pixel values */
void run_kernel(

    // Parametrar
    const uint8_t *input,
    uint8_t *output,
    int height,
    int width,
    const int *kernel,
    int kernel_size,
    int scale_factor,
    int absolute_value)
{
    if (scale_factor == 0)
    {
        return;
    }

    if (kernel_size != 3 && kernel_size != 5) {
        return
    }

    if (height < kernel_size || width < kernel_size) {
        return;
    }

    int rad = kernel_size / 2;

    // Copying original picture to outputpicture...
    for (int i = 0; i < height * width; i++)
    {
        output[i] = input[i];
    }

    // Iterating through inner pixels...
    for (int y = rad; y < height - rad; y++)
    {

        for (int x = rad; x < width - rad; x++)
        {

            int sum = 0;

            for (int kernel_y = 0; kernel_y < kernel_size; kernel_y++)
            {

                for (int kernel_x = 0; kernel_x < kernel_size; kernel_x++)
                {

                    int x_pixel = x + kernel_x - rad;
                    int y_pixel = y + kernel_y - rad;

                    int input_index = y_pixel * width + x_pixel;
                    int kernel_index = kernel_y * kernel_size + kernel_x;

                    int pixel_value = input[input_index];
                    int kernel_value = kernel[kernel_index];

                    sum += pixel_value * kernel_value;
                }
            }

            int result = sum / scale_factor;

            if (absolute_value && result < 0)
            {
                result = -result;
            }

            if (result < 0)
            {
                result = 0;
            }
            else if (result > 255)
            {
                result = 255;
            }

            int index_xy = y * width + x;

            output[index_xy] = result;
        }
    }
}