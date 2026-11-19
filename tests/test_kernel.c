#include <stdio.h>
#include <stdint.h>
#include "kernel.h"
#include "filter.h"

int main(void) {

uint8_t input[9] = {
    100, 100, 100,
    100,  90, 100,
    100, 100, 100
};

uint8_t output[9];

edge_detection(input, output, 3, 3, 3);

if (output[4] == 80) {
    printf("TEST GODKÄNT!\n");
} else {
    printf("TEST MISSLYCKADES!\n");
}

    return 0;
}