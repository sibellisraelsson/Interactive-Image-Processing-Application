#include "kernel.h"

void apply_kernel(
    const uint8_t *input,
    uint8_t *output,
    int height,
    int width,
    const int *kernel,
    int kernel_size,
    int divisor)
{
    if (divisor == 0) {
        return;
    }

    int rad = kernel_size / 2;

    // Kopierar in orginalbilden till outputbilden.
    for (int i = 0; i < height * width; i++)
    {
        output[i] = input[i];
    }

    // Går igenom innersta pixlarna, dvs utan kanter.
    for (int y = rad; y < height - rad; y++)
    {

        for (int x = rad; x < width - rad; x++)
        {

            int sum = 0;

            for (int ky = 0; ky < kernel_size; ky++)
            {

                for (int kx = 0; kx < kernel_size; kx++)
                {

                    int x_pixel = x + kx - rad;
                    int y_pixel = y + ky - rad;

                    int pixel_index = y_pixel * width + x_pixel;
                    int kernel_index = ky * kernel_size + kx;

                    int pixel_value = input[pixel_index];
                    int kernel_value = kernel[kernel_index];

                    sum += pixel_value * kernel_value;
                }
            }

            int result = sum / divisor;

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
