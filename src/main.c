#include "dtekv-lib.h"
#include "kernel.h"
#include "filter.h"

// Tillfällig avbrottshanterare
void handle_interrupt(unsigned cause) {
    (void)cause;
}

int main(void) {
    
    uint8_t testArray[9] = {
        10, 20, 30,
        40, 100, 60,
        70, 80, 90
    };
    
    int kernelArray[9] = {
        1, 1, 1,
        1, 1, 1,
        1, 1, 1
    };

    uint8_t outputArray[9];

    run_kernel(testArray, outputArray, 5, 5, kernelArray, 3, 9);
}