#include "kernel.h"
#include "filter.h"
#include "C:\dev\Interactive-Image-Processing-Application\src\imageConverter\image_data.h"
#define STB_IMAGE_IMPLEMENTATION
#include "C:\dev\Interactive-Image-Processing-Application\src\imageConverter\stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "C:\dev\Interactive-Image-Processing-Application\src\imageConverter\stb_image_write.h"

// Tillfällig avbrottshanterare
void handle_interrupt(unsigned cause)
{
    (void)cause;
}

int main(void)
{

    uint8_t outputData[HEIGHT * WIDTH];

    edge_detection(imageData, outputData, HEIGHT, WIDTH, 3);

    // test
    stbi_write_png("filtered.png", WIDTH, HEIGHT, 1, outputData, WIDTH);
}