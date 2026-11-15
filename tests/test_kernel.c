#include <stdio.h>
#include <stdint.h>
#include "kernel.h"

int main(void) {

    uint8_t testArray[25] = {
        10, 20, 30, 40, 50,
        40, 100, 60, 76, 77,
        70, 80, 90, 67, 67,
        67, 84, 93, 74, 84,
        47, 84, 72, 92, 74
    };

    int kernelArray[9] = {
        1, 1, 1,
        1, 1, 1,
        1, 1, 1
    };

    uint8_t outputArray[25] = {0};

        run_kernel(testArray, outputArray, 5, 5, kernelArray, 3, 9);


    printf("Mittenpixel: %u\n", (unsigned)outputArray[4]);

    if (outputArray[12] == 80) {
        printf("TEST GODKÄNT!\n");
    } else {
        printf("TEST MISSLYCKADES!\n");
        return 1;
    }

    return 0;
}