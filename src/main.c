#include "kernel.h"
#include "filter.h"
#include "C:\dev\Interactive-Image-Processing-Application\src\imageConverter\image_data.h"
#define STB_IMAGE_IMPLEMENTATION
#include "C:\dev\Interactive-Image-Processing-Application\src\imageConverter\stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "C:\dev\Interactive-Image-Processing-Application\src\imageConverter\stb_image_write.h"

#define HEIGHT 64
#define WIDTH 64
#define PIXELS (HEIGHT * WIDTH)

static uint8_t input[PIXELS];
static uint8_t temp_result[PIXELS];
static uint8_t output[PIXELS];


// Tillfällig avbrottshanterare
void handle_interrupt(unsigned cause)
{
    (void)cause;
}

int main(void) {

    int height;
    int width;
    
    int filter1 = 1;
    int filter2 = 2;

    int kernel_size1 = 3;
    int kernel_size2 = 3;

    // 1. Ta emot bilddata och dimmensioner.

    // 2. Kontrollera att bilddimentionerna är gilltiga.

    // 3. Läs filterval och invänta knapptryckningar.

    // 4. Anropa choose_filter() för första filtret.

    // 5. Anropa choose_filter() för eventuellt andra filter filtret.

    // 6. Skicka tillbaka den bearbetade bilden.


    choose_filter(input, temp_result, 5, 5, filter1, kernel_size1);
    choose_filter(temp_result, output, 5, 5, filter2, kernel_size2);

    return 0;
}