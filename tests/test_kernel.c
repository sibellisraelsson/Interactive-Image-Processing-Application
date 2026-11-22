
#include <stdio.h>
#include <stdint.h>
#include "filter.h"

int main(void) {

    uint8_t testArray[25] = {
        10, 20, 30, 40, 50,
        40, 100, 60, 76, 77,
        70, 80, 90, 67, 67,
        67, 84, 93, 74, 84,
        47, 84, 72, 92, 74
    };

    uint8_t tempArray[25] = {0};
    uint8_t outputArray[25] = {0};

    // Första filtret: Box blur 3x3
    box_blur(testArray, tempArray, 5, 5, 3);

    // Andra filtret: Sharpen 3x3
    sharpen(tempArray, outputArray, 5, 5, 3);

    printf("Original: %u\n", (unsigned)testArray[12]);
    printf("Efter Box blur: %u\n", (unsigned)tempArray[12]);
    printf("Efter Sharpen: %u\n", (unsigned)outputArray[12]);

    if (tempArray[12] != 80) {
        printf("BOX BLUR MISSLYCKADES!\n");
        return 1;
    }

    printf("\nSlutlig bild:\n");

    for (int i = 0; i < 25; i++) {
        printf("%3u ", (unsigned)outputArray[i]);

        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }

    if (tempArray[12] == 80 && outputArray[12] == 105) {
    printf("TEST GODKÄNT!\n");
} else {
    printf("TEST MISSLYCKADES!\n");
    return 1;
}

    return 0;
}
