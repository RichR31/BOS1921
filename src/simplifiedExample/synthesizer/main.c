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
 * This simplified example code demonstrates how to synthesize waveforms using the BOS1921 IC. This code currently runs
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

#include <stdlib.h>

#include "bos1921.h"
#include "simplifiedBsp.h"

#define MAIN_LOOP_DELAY_MS (5000)


static const Slice SLICES[2] = {
    {.mVAmp = 60000, .cycles = 5, .mHzFreq = 200000, .continuous = false, .mode = SLICE_MODE_UNIPOLAR_POSITIVE,
        .halfCycle = false, .phase180 = false, .shapeUp = SHAPE_UP_DOWN_32_MS, .shapeDown = 0},
    {.mVAmp = 45000, .cycles = 2, .mHzFreq = 100000, .continuous = false, .mode = SLICE_MODE_UNIPOLAR_POSITIVE,
        .halfCycle = false, .phase180 = false, .shapeUp = 0, .shapeDown = 0}
};

static const WaveSynthesizer WAVES[1] = {
    {.slices = SLICES, .firstSliceIndex = 0, .nbSlices = ARRAY_SIZE(SLICES), .count = 1}
};


static bool initRam(void)
{
    /******************************************/
    /************** Set RAM Data **************/
    /******************************************/

    bool res = true;
    //Encode all slices to write contiguously at SLICE_BLOCK_START_ADDRESS in the RAM
    uint16_t* encodedSlices = calloc(ARRAY_SIZE(SLICES), NBR_OF_BYTES_IN_SLICE_OR_WAVE_BLOCK); //Make sure enough memory is allocated
    res = encodeSlice(encodedSlices, SLICES, ARRAY_SIZE(SLICES));
    res = res && wfsRamAccessWrite(encodedSlices, ARRAY_SIZE(SLICES) * NBR_OF_WORDS_IN_SLICE_OR_WAVE_BLOCK, SLICE_BLOCK_START_ADDRESS);
    free(encodedSlices);

    //Encode all waves to write contiguously at WAVE_BLOCK_START_ADDRESS in the RAM
    uint16_t* encodedWave = calloc(ARRAY_SIZE(WAVES), NBR_OF_BYTES_IN_SLICE_OR_WAVE_BLOCK); //Make sure enough memory is allocated
    res = res && encodeWave(encodedWave, WAVES, ARRAY_SIZE(WAVES));
    res = res && wfsRamAccessWrite(encodedWave, ARRAY_SIZE(WAVES) * NBR_OF_WORDS_IN_SLICE_OR_WAVE_BLOCK, WAVE_BLOCK_START_ADDRESS);
    free(encodedWave);

    return res;
}

void synthesizerPlayHaptic(void)
{
    // NUM(waves) - 1 is the last wave to play, in this example there is only one wave
    wfsSynthesizerCmd(0x0, ARRAY_SIZE(WAVES) - 1, false, false, false, false, false);
    registerWriteField(&bos1921RegistersFields.OE, 1);
}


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

    //Change mode to RAM Synthesis
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_MODE, PLAY_MODE_SYNTHESIZER);

    initOK = initOK && initRam();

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
