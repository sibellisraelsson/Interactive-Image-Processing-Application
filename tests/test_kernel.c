
#include <stdio.h>
#include <stdint.h>
#include "filter.h"

int main(void)
{
    uint8_t testArray[25] = {
        10, 20, 30, 40, 50,
        40, 100, 60, 76, 77,
        70, 80, 90, 67, 67,
        67, 84, 93, 74, 84,
        47, 84, 72, 92, 74
    };

    // Varje rad: filterval, kernelstorlek, förväntat resultat
    int tests[7][3] = {
        {1, 3, 80},   // Box blur 3x3
        {1, 5, 65},   // Box blur 5x5
        {2, 3, 150},  // Sharpen 3x3
        {3, 3, 80},   // Gaussian blur 3x3
        {3, 5, 75},   // Gaussian blur 5x5
        {4, 3, 86},   // Edge detection 3x3
        {4, 5, 255}   // Edge detection 5x5
    };

    int passed = 0;

    // Testa varje filterkombination
    for (int i = 0; i < 7; i++)
    {
        uint8_t outputArray[25] = {0};

        int filter = tests[i][0];
        int kernel_size = tests[i][1];
        int expected = tests[i][2];

        choose_filter(testArray, outputArray,
                      5, 5, filter, kernel_size);

        printf("Filter %d, Kernel %dx%d: ",
               filter, kernel_size, kernel_size);

        printf("Resultat = %u, Förväntat = %d\n",
               (unsigned)outputArray[12], expected);

        if (outputArray[12] == expected)
        {
            printf("TEST GODKÄNT!\n\n");
            passed++;
        }
        else
        {
            printf("TEST MISSLYCKADES!\n\n");
        }
    }

    // Testa två filter efter varandra
    uint8_t tempArray[25] = {0};
    uint8_t finalArray[25] = {0};

    choose_filter(testArray, tempArray, 5, 5, 1, 3);
    choose_filter(tempArray, finalArray, 5, 5, 2, 3);

    printf("Testar Box blur + Sharpen:\n");

    if (tempArray[12] == 80 && finalArray[12] == 105)
    {
        printf("TEST GODKÄNT!\n\n");
        passed++;
    }
    else
    {
        printf("TEST MISSLYCKADES!\n\n");
    }

    printf("Totalt: %d av 8 tester godkända.\n", passed);

    return passed == 8 ? 0 : 1;
}
