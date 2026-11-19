#include "kernel.h"
#include "filter.h"


void box_blur(const uint8_t *input, uint8_t *output, int height, int width, int kernel_size) {
    
    // Checkar giltig kernel_size.
    if (kernel_size != 3 && kernel_size != 5) {
        return;
    }

    int scale_factor = kernel_size * kernel_size;

    int box_blur_kernel[25];

    for (int i = 0; i < kernel_size * kernel_size; i++) {
        box_blur_kernel[i] = 1;
    }
    
    run_kernel(input, output, height, width, box_blur_kernel, kernel_size, scale_factor);
}

void sharpen(const uint8_t *input, uint8_t *output, int height, int width, int kernel_size) {
    
    // Checkar giltig kernel_size.
    if (kernel_size != 3) {
        return;
    }
    
    int scale_factor = 1;

    int sharpen_kernel[9] = {
        0, -1, 0, 
        -1, 5, -1,
        0, -1, 0
    };
    
    run_kernel(input, output, height, width, sharpen_kernel, kernel_size, scale_factor);
}