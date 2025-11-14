// Copyright (c) 2025 Boreas Technologies All rights reserved.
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
 * This simplified example code demonstrates how to synthesize waveforms using the BOS1921 IC. This example uses an
 *already encoded RAM payload from Haptic Studio application. This code currently runs on the BOS1921-KIT. To run the
 *code provided in this file on another platform, you need to implement your bsp with the following functions: -bool
 *initBoard(void); -bool i2cWrite(uint16_t address, void* data, size_t num); -bool i2cRead(uint16_t address, void* data,
 *size_t num); -void waitMs(uint32_t timeMs);
 *
 * The code is meant to show low level operations with the BOS1921 with as little abstractions as possible. The code
 * provides minimal error checking. It is intended to be used as a starting point for your project. To use the full
 * driver, please refer to the standard example code based on the dk-core library.
 **********************************************************************************************************************/

#include <boreasUtils/data.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "bos1921.h"
#include "simplifiedBsp.h"

#define MAIN_LOOP_DELAY_MS (8000)
#define BOS1921_RAM_SIZE_BYTE (1024 * sizeof(uint16_t))
#define RAM_START_ADDRESS (0)
#define RAM_END_ADDRESS (0x0000 + NUMBER_OF_WAVEFORM - 1)

// Waveform with 1 slice, Amplitude: 60V, Frequency 300Hz, shapeUp: 2048 ms, shapeDown: 2048 ms
static const char* HAPTIC_STUDIO_WAVEFORM_EXPORT =
    "002D002F0001000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
    "0000000000000000000000000000000000000000000000000000000000000000000A1A034C04EE";

static const uint16_t NUMBER_OF_WAVEFORM = 1;

typedef struct
{
    uint16_t buffer[BOS1921_RAM_SIZE];
    size_t usedSize;
} RamBuffer;

RamBuffer ramBuffer;

static bool convertHexBlob(uint16_t* wave, size_t* length)
{
    uint16_t ramUseSize = strlen(HAPTIC_STUDIO_WAVEFORM_EXPORT) / 4;

    if (ramUseSize > BOS1921_RAM_SIZE_BYTE || length == NULL || ramUseSize > *length)
    {
        return false;
    }

    hexStringToUint16Array(HAPTIC_STUDIO_WAVEFORM_EXPORT, wave, ramUseSize);
    *length = ramUseSize;

    return true;
}

void synthesizerPlayHaptic(void)
{
    wfsSynthesizerCmd(RAM_START_ADDRESS, RAM_END_ADDRESS, false, false, false, false, false);
    registerWriteField(&bos1921RegistersFields.OE, 1);
}

int main(void)
{
    /******************************************/
    /************* Initialization *************/
    /******************************************/
    bool initOK = initBoard();

    // Verify Chip ID to wake up IC, also serves as a check for the I2C communication
    initOK = initOK && i2cCheck();

    // Soft reset to ensure the IC is in a known state
    initOK = initOK && softReset();

    // Change mode to RAM Synthesis
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_MODE, PLAY_MODE_SYNTHESIZER);

    /******************************************/
    /************** Set RAM Data **************/
    /******************************************/
    size_t bufferSize = sizeof(ramBuffer.buffer);
    initOK = initOK && convertHexBlob(ramBuffer.buffer, &bufferSize);
    ramBuffer.usedSize = bufferSize;

    // Write wave to RAM
    initOK = initOK && wfsBurstRamWriteCmd(ramBuffer.buffer, ramBuffer.usedSize, 0);

    /******************************************/
    /**************** Wfs Play ****************/
    /******************************************/

    while (initOK)
    {
        // Verify waveform is done playing
        uint16_t playStValue = 0;
        if (registerReadField(&bos1921RegistersFields.PLAYST, &playStValue) && playStValue == PLAYST_WAVEFORM_IS_DONE)
        {
            synthesizerPlayHaptic();
        }
        waitMs(MAIN_LOOP_DELAY_MS);
    }
}
