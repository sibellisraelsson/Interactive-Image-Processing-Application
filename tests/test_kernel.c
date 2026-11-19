#include <stdio.h>
#include <stdint.h>
#include "kernel.h"
#include "filter.h"

int main(void) {

    uint8_t testArray[25] = {
        10, 20, 30, 40, 50,
        40, 100, 60, 76, 77,
        70, 80, 90, 67, 67,
        67, 84, 93, 74, 84,
        47, 84, 72, 92, 74
    };

    uint8_t outputArray[25] = {0};

        box_blur(testArray, outputArray, 5, 5, 5);


    printf("Mittenpixel: %u\n", (unsigned)outputArray[12]);

    if (outputArray[12] == 65) {
        printf("TEST GODKÄNT!\n");
    } else {
        printf("TEST MISSLYCKADES!\n");
        return 1;
    }

    return 0;
}