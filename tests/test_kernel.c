#include <stdio.h>
#include <stdint.h>
#include "kernel.h"
#include "filter.h"

int main(void) {

    uint8_t input[9] = {
    100, 100, 100,
    100, 100, 100,
    100, 100, 100
};

uint8_t output[9];

sharpen(input, output, 3, 3, 3);

printf("Mittenpixel: %u\n", (unsigned)output[4]);

if (output[4] == 100) {
    printf("TEST GODKÄNT!\n");
} else {
    printf("TEST MISSLYCKADES!\n");
    return 1;
}

    return 0;
}