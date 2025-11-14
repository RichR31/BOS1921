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
#include <string.h>

#include "bos1921.h"
#include "simplifiedBsp.h"

#define BOS1921_RAM_SIZE_BYTE (1024 * sizeof(uint16_t))

typedef struct
{
    uint16_t startAddress;
    uint16_t endAddress;
    bool repeat;
} WaveformInfo;

/*****************  CONFIGURATION - EDITED BY USER *****************/
/* 1st example, 2 waveforms with 1 slice,
 * 1 - One slice, Amplitude: 60V, Frequency 250Hz
 * 2 - One slice, Amplitude: 40V, Frequency: 200Hz
 */

static const char* HAPTIC_STUDIO_WAVEFORM_EXPORT =
    "0000000B002A005D00A100F5015401BB0226029202F9035803AB03F004230442044D0442042303F003AB035802F90292022601BB015400F500"
    "A1005D002A000000000004001200280046006B009700C800FD0135016F01A801E0021502460272029802B602CC02D902DE02D902CC02B60298"
    "02720246021501E001A8016F013500FD00C80097006B0046002800120000";

static const WaveformInfo WAVEFORM_INFO[] = {
    {.startAddress = 0, .endAddress = 39, .repeat = false},
    {.startAddress = 40, .endAddress = 71, .repeat = false},
};

/* 2nd example, 1 sweep,
 * 1 - Samples Count: 737, Sample rate: 8ksps
 */

/*
static const char* HAPTIC_STUDIO_WAVEFORM_EXPORT =
"00020009001400230036004D0069008800AA00D000F901240152018101B201E50217024B027D02B002E00310033E0369039103B603D903F604100425043604420449044B0448044004330421040A03EE03CE03AA03820357032902F802C50290025A022401ED01B70182014F011D00EE00C2009A00760055003A00240013000700010001000700120023003900550076009C00C500F301240158018E01C70200023A027302AC02E40319034D037C03A803CF03F2040F042804390445044B0449044304340421040703E703C2039703690336030002C7028C0250021301D6019A0160012700F300C10096006D004C002F001A000A0002000100070014002800430064008B00B800E9011F0158019501D302140252029302D0030D0345037A03AA03D503FA0419043004410449044B04440435041F040203DE03B30382034D031302D502950253021001CE018C014D011100D900A6007900520032001A000900020002000B001C00350056007F00AE00E3011D015C019E01E20227026D02B102F30332036D03A303D203FA041B04340444044B0449043D0429040C03E703BA0386034D030E02CB0285023E01F501AE0168012700E800B0007E005400310018000700010004001100280047007000A000D801160159019F01E90233027D02C7030C034F038A03C103EE041404300443044B0448043C0424040403D903A7036C032C02E6029C0250020301B6016C012500E300A8007400490027001000030001000B0020003F0068009B00D60117015F01AB01F90248029802E4032D037003AC03E0040B042B0441044B0448043B042103FD03CE03960356030F02C30273022201D00180013400ED00AD007600480025000D000100030010002A004F008000BA00FC0147019501E8023B028F02E0032D037403B303E8041404330446044B0444042F040E03E103A90368031F02D0027C022601D0017C012C00E200A10068003B001A000700000009001E0041007000AA00EF013A018D01E3023B029302E80338038103C103F70420043C044A0449043A041D03F203BB0379032E02DB0284022A01D00178012500D80095005C00310012000300020011002F005A009300D70125017901D3022F028B02E40338038403C603FD04260440044B04460431040D03DB039B035102FE02A5024801E9018C013400E3009C005F003100120002000300150037006700A600EF0143019D01FD025D02BC0316036903B203EE041D043C044A04470433040E03DA0398034B02F30296023301D20172011800C800810049001F00080001000C00290057009400DE0133019001F2025602B90316036D03B703F504230440044B0443042A03FD03C20377032302C4026001FA0196013600DF009300540026000A0000000B00270056009600E3013C019E0204026C02D10330038603CF040904320447044A0437041303DB0394033F02E0027A021001A8014400E800980057002700090001000C002D006000A400F7015501BC0227029102F8035703AA03EF04210441044B0440042103ED03A8035402F3028B021E01B2014A00EB0098005400240007000100110035006E00B80111017601E1025002BD0324038003D0040C043604490447042E03FE03BC03690308029E022E01BE015300EF009A00540023000600020014003D007B00CA012A01930204027502E4034A03A403EE04230443044B043B041303D70386032702BC024A01D7016600FF00A4005B0025000700010014003F007F00D3013601A40218028D02FD036403BC0401043104480448042C03FA03B2035702EE027C02050190012200C0006E0032000C0001000F0036007600C9012E019E0215028D0300036903C204080435044A0444042403EB039B033A02CA025301D9016300F60099004F001C000300050023005A00A80109017901F1026D02E4035303B203FD043104490446042703EE039D033A02C7024D01D0015800EA008D004400150001000A002F006F00C5012F01A5022202A00317038203D9041B0441044B0437040703BD035D02ED027101F101750101009E0050001A0003";
static const WaveformInfo WAVEFORM_INFO[] = {
{
    .startAddress = 0,
    .endAddress =  736,
    .repeat = false,
    .waitTimeMs = 100
  }
};
*/

/*******************************************************************/

static const uint16_t PLAY_RATE = _8_KSPS;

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

    // Verify Chip ID to wake up IC, also serves as a check for the I2C communication
    initOK = initOK && i2cCheck();

    // Soft reset to ensure the IC is in a known state
    initOK = initOK && softReset();

    // Change mode to RAM Synthesis
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_MODE, PLAY_MODE_RAM);
    // Set sampling rate
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_SRATE, PLAY_RATE);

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

    if (initOK)
    {
        while (true)
        {
            waitWaveformDone();

            registerWriteField(&bos1921RegistersFields.OE, 1);

            for (size_t i = 0; i < DATA_ARRAY_LENGTH(WAVEFORM_INFO); i++)
            {
                wfsRamPlaybackCmd(WAVEFORM_INFO[i].startAddress, WAVEFORM_INFO[i].endAddress,
                                  WAVEFORM_INFO[i].startAddress, WAVEFORM_INFO[i].repeat);
            }

            waitMs(5000);
        }
    }
}
