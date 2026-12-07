/* 
* Author: Sibell Israelsson, Matilda Skjönsberg
*
* Handles inputs from the DTEK-V board's switches and buttons.
* Manages which filter to be selected, kernel sizes, resetting the image and storage of the processed image in SDRAM
*
*/

#include "kernel.h"
#include "filter.h"
#include "image_data.h"
#include <stdio.h>
#include <stdbool.h>
extern void print(const char *);
extern void printc(const char);

#define QUEUESIZE 2
int queue[QUEUESIZE];
int size_queue[QUEUESIZE];
int current_queue_size = 0;

const int MAX_LENGTH = 1280;
const int IMAGE_HEIGHT = HEIGHT;
const int IMAGE_WIDTH = WIDTH;
uint8_t image[HEIGHT * WIDTH];
uint8_t output_data[HEIGHT * WIDTH];

/* Placeholder for interrupt-handler*/
void handle_interrupt(unsigned cause)
{
    (void)cause;
}

/*
Return value: the ten least significant bits of the return value should contain data from
the switches. SW1 corresponds to the least significant bit. All other bits of the return
value must be zero.
*/

/* Reads the current state of the switches on the board */
int get_sw(void)
{
    volatile int *p = (volatile int *)0x04000010;
    int switches = *p;
    return 1023 & switches;
}

/* When button is not pressed, it will return 0. */
int get_btn(void)
{
    volatile int *p = (volatile int *)0x040000d0;
    return 1 & *p; // vad betyder det om lsb är 1 eller 0?
}

/* Put selected filter in queue */
void queue_filter(int filter_index)
{
    if (current_queue_size >= QUEUESIZE)
        return;
    queue[current_queue_size] = filter_index;
    current_queue_size++;
}

/* Put selected size in size_queue */
void queue_size(int size)
{
    if ((current_queue_size >= QUEUESIZE) | (current_queue_size <= 0))
        return;

    if (size == 0)
        size_queue[current_queue_size - 1] = 3;
    if (size == 1)
        size_queue[current_queue_size - 1] = 5;
}

void overwrite_image_data(uint8_t image[], uint8_t data[])
{
    for (int i = 0; i < IMAGE_HEIGHT * IMAGE_WIDTH; i++)
    {
        image[i] = data[i];
    }
}

/* Detect if a switch is flipped */
bool detect_edge(int *previous, int current)
{
    if (current != *previous)
    {
        *previous = current;
        return true;
    }
    return false;
}

int main(void)
{
    /* Control the size of the input data */
    if ((HEIGHT > MAX_LENGTH) || (WIDTH > MAX_LENGTH))
    {
        print("Image too large!\n");
        return 1;
    }

    volatile uint8_t *sdram = (volatile uint8_t *)0x100000;

    overwrite_image_data(image, image_data);


    print("==================================================\n");
    print("Hello! This is a interactive image processor.\n");
    print("This is what you can do:\n");

    print("==================================================\n");

    print("[SWITCH 9]  Flips between kernel sizes 3x3 and 5x5 and selects it\n");
    print("[SWITCHES 0-3]  Applies different filters onto your image "
                " (0: box blur, 1: sharpen, "
                " 2: Gaussian blur, 3: edge detection)\n");
    print("[SWITCH 8]  Reset your image\n");
    print("[LOWER BUTTON]  Save the result by pressing the lower button\n");

    print("==================================================\n");

    // set switches previous values according to their starting postitions

    int switches = get_sw();
    int previous_btn = get_btn();
    int current_state;
    int current_size;
    int current_btn;
    int current_reset;

    int box = switches & 1;
    int sharp = (switches >> 1) & 1;
    int gaussian = (switches >> 2) & 1;
    int edge = (switches >> 3) & 1;

    int previous_state[] = {box, sharp, gaussian, edge};
    int previous_size = switches >> 9;
    int previous_reset = (switches >> 8) & 1;

    while (1)
    {
        switches = get_sw();
        current_size = switches >> 9;
        current_reset = (switches >> 8) & 1;

        /* Detect if reset switch is flipped and reset if it is */
        if (detect_edge(&previous_reset, current_reset))
        {
            overwrite_image_data(image, image_data);
            print("Image reset to original!\n");
        }

        /* Detect if the kernel size switch is flipped */
        if (detect_edge(&previous_size, current_size))
        {
            if (current_size == 0)
                print("Selected kernel size 3!\n");
            else if (current_size == 1)
                print("Selected kernel size 5!\n");
        }

        /* Detect if any of the filter switches flip and queue filter if so */
        for (int i = 1; i < 5; i++)
        {
            current_state = switches & 1;
            if (detect_edge(&previous_state[i - 1], current_state))
            {
                queue_filter(i);
                queue_size(current_size);
            }
            switches = switches >> 1;
        }

        /* Apply any queued filters to image in order */
        if (current_queue_size > 0)
        {
            for (int i = 0; i < current_queue_size; i++)
            {
                choose_filter(image, output_data, IMAGE_HEIGHT, IMAGE_WIDTH, queue[i], size_queue[i]);

                switch (queue[i])
                {
                case (1):
                    print("Applied box blur to the image!\n");
                    break;

                case (2):
                    print("Applied sharpen to the image!\n");
                    break;

                case (3):
                    print("Applied gaussian blur to the image!\n");
                    break;

                case (4):
                    print("Applied edge detection to the image!\n");
                    break;
                }

                overwrite_image_data(image, output_data);
            }
            current_queue_size = 0;
        }

        /* Save modified image to sdram if button is pushed */
        current_btn = get_btn();

        if ((current_btn != 0) && (previous_btn == 0))
        {
            for (int i = 0; i < HEIGHT * WIDTH; i++)
            {
                sdram[i] = image[i];
            }
            print("Image saved to sdram!\n");
            print("Use command 'dtekv-download <file> <address> <size>' to download the binary result. \n");
        }
        previous_btn = current_btn;
    }

    return 0;
}