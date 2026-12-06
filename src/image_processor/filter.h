/* 
* Author: Sibell Israelsson
*
* The header file for filter
*/

#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>

void choose_filter(
    const uint8_t *input,
    uint8_t *output,
    int height,
    int width,
    int filter,
    int kernel_size
);

void box_blur(const uint8_t *input, 
    uint8_t *output, 
    int height, 
    int width,
    int kernel_size
);

void sharpen(const uint8_t *input, 
    uint8_t *output, 
    int height, 
    int width,
    int kernel_size
);

void gaussian_blur(const uint8_t *input, 
    uint8_t *output, 
    int height, 
    int width,
    int kernel_size
);

void edge_detection(const uint8_t *input, 
    uint8_t *output, 
    int height, 
    int width,
    int kernel_size
);

#endif
