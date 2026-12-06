/* 
* Author: Sibell Israelsson
*
* The header file for kernel
*/

#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

void run_kernel(
    const uint8_t *input,
    uint8_t *output,
    int height,
    int width, 
    const int *kernel, 
    int kernel_size,
    int scale_factor,
    int absolute_value
);

#endif