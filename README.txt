================================
  INTERACTIVE IMAGE PROCESSING APPLICATION
================================

1. ABOUT THE PROJECT
--------------------
The interactive image processing application is used with the DTEK-V board and RISC-V toolchain to process images and apply different filters by using image-processing kernels. The program is partly run on a computer, and partly run on the DTEK-V board. 

2. FEATURES
-----------
-Four different kinds of filters: box blur, sharpen, gaussian blur and edge detection.
-Two kernel sizes (3x3 and 5x5) can be selected for each filter.
-Interactive control of filters and kernel sizes using the switches on the DTEK-V board. 
-Ability to save the processed image to the board's SDRAM.

3. REQUIREMENTS
---------------
The DTEK-V board is used to run main.c in the image_processor folder, and is required to give input and to save the results. 

4. HOW TO USE
-------------

IMAGE CONVERSION: 

The imageConverter is used to convert an image into a grayscale and an appropriate resolution before it can be processed with the board. This program is run on the computer, and creates an image_data.h file that contains a pixel array that will be processed in the main program. This program also uses the STB image libraries to help convert the image into a pixel array. 


IMAGE PROCESSING:

The main.c file in the image_processor folder is run on the DTEK-V board. When running the program, the DTEK-V can be used to process the image:

-the leftmost switch is used to set the current kernel size (3 or 5).

-the four rightmost switches are used to apply different filters. The filter is applied when the switch is flipped, and will use the current kernel size that is selected.

- second switch from the left is used to reset the image to its original appearance. 

-the lower button is used to save the current version of the image to the DTEK-V board's sdram. 


EXPORTING THE RESULT:

When the image has been uploaded to the sdram, it can be downloaded to the computer using the DTEK-V download command, which creates a .bin file in the image_processor folder.

The result is created by transferring the .bin file to the image_result folder, where the to_png.c program uses the STB image library to convert the binary file into a final PNG. 

HOW TO RUN:

Make sure you are standing in the "image_converter" folder.

1. Compile the "imageConverter.c" file:

        gcc imageConverter.c -lm

2. Run the a.out file that will appear in the same folder:
    
        ./a.out

3. Copy the image_data.h file to the image_processor folder with the following command: 
  
        cp image_data.h ../image_processor/

        head -n 4 ../image_processor/image_data.h

4. For this next step. Make sure you are standing in the head-folder since you will now run:
  
       make -B main.bin SOURCES="boot.S dtekv-lib.c src/image_processor/main.c src/image_processor/filter.c src/image_processor/kernel.c"

      This way, only the boards source files are built.

5. Boot up the board with:
          
          dtekv-run main.bin
  (In some cases the board wont connect, try: jtagd --user-start)
  
6. Apply desired filters (for further detailed instructions look further up in this document)

7. Save the results and press Ctrl+C in the terminal running dtekv-run.
8. Open a new terminal and make sure you are standing in the image_result folder. Here, run this command:
            
        dtekv-download output.bin 0x100000 1004800 
  
  (the array length may vary, but with our picture this is the accurate size).

9. Compile to_png.c:
  
        gcc to_png.c -o to_png
10. Run to_png.c:
  
        ./to_png



5. PROJECT STRUCTURE
--------------------

Interactive-Image-Processing-Application/
│
└── src/
    │
    ├── image_converter/
    │   ├── imageConverter.c
    │   ├── stb_image.h
    │   └── stb_image_write.h
    │
    ├── image_processor/
    │   ├── filter.c
    │   ├── filter.h
    │   ├── kernel.c
    │   ├── kernel.h
    │   └── main.c
    │
    └── image_result/
        ├── to_png.c
        └── stb_image_write.h

6. AUTHORS
----------
Sibell Israelsson
Matilda Skjönsberg

