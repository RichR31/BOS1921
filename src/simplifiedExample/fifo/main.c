// Copyright (c) 2024 Boreas Technologies All rights reserved.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.

// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//


/***********************************************************************************************************************
 * This simplified example code demonstrates how to use FIFO with the BOS1921 IC. This code currently runs
 * on the BOS1921-KIT. To run the code provided in this file on another platform, you need to implement your bsp with
 * the following functions:
 *    -bool initBoard(void);
 *    -bool i2cWrite(uint16_t address, void* data, size_t num);
 *    -bool i2cRead(uint16_t address, void* data, size_t num);
 *    -void waitMs(uint32_t timeMs);
 *
 * The code is meant to show low level operations with the BOS1921 with as little abstractions as possible. The code
 * provides minimal error checking. It is intended to be used as a starting point for your project. To use the full
 * driver, please refer to the standard example code based on the dk-core library.
 **********************************************************************************************************************/

#include<boreasUtils/data.h>

#include "bos1921.h"
#include "simplifiedBsp.h"
#include "waveformGenerator.h"


#define MAIN_LOOP_DELAY_MS (5000)
#define MAIN_LOOP_WAVE_ITERATIONS (10)

static const int16_t WAVEFORM_MAX_VOLTAGE = 60; //Volt max
static const int16_t WAVEFORM_MIN_VOLTAGE = -10; //Volt min
static const uint16_t WAVEFORM_FREQUENCY = 200; //Hz
static const uint16_t PLAY_RATE = _16_KSPS; //kSPS

typedef struct
{
    uint16_t data[4096]; //10KB FIFO buffer
    size_t contentSize;
    size_t index;
} FifoBuffer;

static FifoBuffer fifo;

int main(void)
{
    /******************************************/
    /************* Initialization *************/
    /******************************************/
    bool initOK = initBoard();

    ////Verify Chip ID to wake up IC, also serves as a check for the I2C communication
    initOK = initOK && i2cCheck();

    //Soft reset to ensure the IC is in a known state
    initOK = initOK && softReset();

    //Change mode to FIFO
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_MODE, PLAY_MODE_FIFO);
    //Set sampling rate
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_SRATE, PLAY_RATE);


    /******************************************/
    /*** Create wave  and init fifo context ***/
    /******************************************/
    size_t fifoBufferSize = DATA_ARRAY_LENGTH(fifo.data);
    fifo.index = 0;
    fifo.contentSize = generateSinWave(fifo.data, fifoBufferSize, WAVEFORM_MAX_VOLTAGE, WAVEFORM_MIN_VOLTAGE, WAVEFORM_FREQUENCY, PLAY_RATE);
    initOK = initOK && fifo.contentSize > 0;


    /******************************************/
    /****************** FIFO ******************/
    /******************************************/

    /*
    * For the purpose of this example, iterating on the wave data allows to play a sine wave with a high number of
    * cycles without having to allocate a large buffer. The wave data is played MAIN_LOOP_WAVE_ITERATIONS times.
    */
    while (initOK)
    {
        //Enable output to start playing the waveform
        registerWriteField(&bos1921RegistersFields.OE, 1);

        uint8_t iter = 0;

        //Play the waveform MAIN_LOOP_WAVE_ITERATIONS times
        while (iter < MAIN_LOOP_WAVE_ITERATIONS)
        {
            uint16_t fifoStateReg;
            uint16_t fifoSpace = 0;
            uint16_t isFifoEmpty = 0;
            if (registerRead(BOS1921_ADDRESS_FIFO_STATE_REG, &fifoStateReg) &&
                decodeFieldValueFromRegister(&bos1921RegistersFields.FIFO_SPACE, fifoStateReg, &fifoSpace) &&
                decodeFieldValueFromRegister(&bos1921RegistersFields.EMPTY, fifoStateReg, &isFifoEmpty))
            {
                if (isFifoEmpty == PLAYST_FIFO_IS_EMPTY && fifoSpace == 0)
                {
                    fifoSpace = 1024;
                }
                for (uint16_t i = 0; i < fifoSpace; i++)
                {
                    registerWrite(BOS1921_ADDRESS_REFERENCE_REG, fifo.data[fifo.index]);
                    fifo.index += 1;
                    if (fifo.index >= fifo.contentSize)
                    {
                        fifo.index = 0;
                        iter++;
                        if (iter == MAIN_LOOP_WAVE_ITERATIONS)
                        {
                            break;
                        }
                    }
                }
            }
        }

        //Disable output as the waveform is done playing
        registerWriteField(&bos1921RegistersFields.OE, 0);

        waitMs(MAIN_LOOP_DELAY_MS);
    }
}
