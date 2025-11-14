# Example code based on the dk-core library

It is recommended to use the dk-core library for the development of applications with the BOS1921. Examples are provided
to demonstrate how to use the library and the BOS1921. See the examples under the folder "applicationExample".


## Example list
- [Button App](buttonHS/README.md) - Demonstrates a button application.<br>
- [Haptic Studio Export Ram Playback](playbackHS/README.md) - Demonstrates how to use a waveform exported from Haptic Studio using the RAM playback.<br>
- [Haptic Studio Export Ram Synthesizer](synthHS/README.md) - Demonstrates how to use a waveform exported from Haptic Studio using the RAM synthesizer.<br>
- [Haptic Studio Export FIFO](fifoHS/README.md) - Demonstrates how to use a waveform exported from Haptic Studio using the FIFO.<br>

## Adapting the code for another platform (another microcontroller)

Examples are built in a way to be easily modified and ported to any platform.
To compile and run properly, the following folders are of importance:

1. boreasHalMcu library:
   The folder *dk-core/contribs/boreasHalMcu* contains the MCU API used by the code to interact with the MCU.<br>

   The project provides a couple of implementations for the STM32 microcontroller family and this code sample use the STM32U5 library because the BOS1921-KIT is based on the STM32U5 microcontroller.<br>

   To port the code for another microcontroller, you will have to replace the library of the STM32U5 by a new one that implements the API for your microcontroller.
   The important API to implement for this project are:
    * gpio.h
    * i2c.h
    * boreasTime.h
   
   Make sure to edit relevant CMakeLists.txt accordingly. There is one per target (example) and a global one. CMakeLists.txt are made to highlight what needs to be
      modified to port the code to another platform.

    Refer to the [BoreasHalMcu](dk-core/contribs/boreasHalMcu/README.md) for more information.

2. Board folder:
    * board/board.h: Define the API use by the application code to interact with the board.
    * board/board0305.c: Implement the board definition of the BOS1921-KIT. If you want to port the code to another platform, you will have to replace this file by a new one that match your board definition.

3. Application common folder:
    * Define the common application code. This is where the main function is defined.

4. Examples folder:
    * Define the application code. This is where you will have to modify the code to match your application. 
   There is one for each compilation target (example). 
   * Examples available are listed in the [Example list](#example-list) section.

5. dk-core and boreasUtils libraries:
    * This is where the BOS1921 driver implemented and button logic is defined. You should not have to modify this code to port the application to another platform.
    * The HapticDriver structure defined in dk-core\include\dk-core\drivers\haptic\bosDriver.h is the driver API used to communicate and control the BOS1921.
    * boreasUtils is a utility library that provides some useful functions to interact with the BOS1921.

6. Cortex architecture
    * By default, the SDK uses cortex-m33. It also supports, m0 and m4. To use the corresponding libbos1921 library for you architecture, modify the cmake-kits.json file to the correct cortext architecture. The MCU_ARCH value can be modify.    
