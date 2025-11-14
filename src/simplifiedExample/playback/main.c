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
 * This simplified example code demonstrates how to use RAM playback with the BOS1921 IC. This code currently runs
 * on the BOS1921-KIT. To run the code provided in this file on another platform, you need to implement your bsp with
 * the following functions:
 *    -bool initBoard(void);
 *    -bool i2cWrite(uint16_t address, void* data, size_t num);
 *    -bool i2cRead(uint16_t address, void* data, size_t num);
 *    -void waitMs(uint32_t timeMs);
 *
 * The code is meant to show low level operations with the BOS1921 with as little abstractions as possible. The code
 * provides minimal error checking. It is intended to be used a simple example. To use the full
 * driver, please refer to the standard example code based on the dk-core library.
 **********************************************************************************************************************/

#include <boreasUtils/data.h>

#include "bos1921.h"
#include "simplifiedBsp.h"
#include "waveformGenerator.h"

static const uint16_t PLAY_RATE = _16_KSPS;

typedef struct
{
    uint16_t buffer[BOS1921_RAM_SIZE];
    size_t usedSize;
} RamBuffer;

typedef struct
{
    uint16_t startAddress;
    uint16_t endAddress;
} WaveformInfo;


RamBuffer ramBuffer;

static bool appendSinWaveform(int16_t maxVoltage, int16_t minVoltage, uint16_t frequency, WaveformInfo* waveformInfo)
{
    if (!waveformInfo)
    {
        return false;
    }
    waveformInfo->startAddress = ramBuffer.usedSize;
    size_t waveformSize = generateSinWave(ramBuffer.buffer + ramBuffer.usedSize, BOS1921_RAM_SIZE - ramBuffer.usedSize, maxVoltage, minVoltage, frequency, PLAY_RATE);
    if (waveformSize > 0)
    {
        waveformInfo->endAddress = waveformInfo->startAddress + waveformSize - 1;
        ramBuffer.usedSize += waveformSize;
        //Ensure the waveform ends with 0
        if (ramBuffer.buffer[waveformInfo->endAddress] != 0 && ramBuffer.usedSize < BOS1921_RAM_SIZE)
        {
            ramBuffer.buffer[ramBuffer.usedSize++] = 0;
            waveformInfo->endAddress++;
        }
        return true;
    }
    return false;
}

static void waitWaveformDone()
{
    uint16_t playst = 0;
    while (1)
    {
        if (registerReadField(&bos1921RegistersFields.PLAYST, &playst) && playst == PLAYST_WAVEFORM_IS_DONE)
        {
            return;
        }
    }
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

    //Change mode to RAM Playback
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_MODE, PLAY_MODE_RAM);
    //Set sampling rate
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_SRATE, PLAY_RATE);

    /******************************************/
    /************** Set RAM Data **************/
    /******************************************/
    WaveformInfo waveInfo[3];

    appendSinWaveform(60, -10, 200, &waveInfo[0]);
    appendSinWaveform(30, -10, 200, &waveInfo[1]);
    appendSinWaveform(15, -10, 200, &waveInfo[2]);
    //Write wave to RAM
    initOK = initOK && wfsBurstRamWriteCmd(ramBuffer.buffer, ramBuffer.usedSize, 0);

    /******************************************/
    /**************** Wfs Play ****************/
    /******************************************/

    if (initOK)
    {
        while (true)
        {
            waitWaveformDone();
            wfsRamPlaybackCmd(waveInfo[0].startAddress, waveInfo[0].endAddress, 0, false);
            registerWriteField(&bos1921RegistersFields.OE, 1);

            waitMs(30);

            waitWaveformDone();
            wfsRamPlaybackCmd(waveInfo[1].startAddress, waveInfo[1].endAddress, 0, false);
            registerWriteField(&bos1921RegistersFields.OE, 1);

            waitMs(30);

            waitWaveformDone();
            wfsRamPlaybackCmd(waveInfo[2].startAddress, waveInfo[2].endAddress, 0, false);
            registerWriteField(&bos1921RegistersFields.OE, 1);

            waitMs(5000);
        }
    }
}
