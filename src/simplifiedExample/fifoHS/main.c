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

#include <string.h>
#include<boreasUtils/data.h>

#include "bos1921.h"
#include "simplifiedBsp.h"
#include "waveformGenerator.h"


#define MAIN_LOOP_DELAY_MS (5000)
#define MAIN_LOOP_WAVE_ITERATIONS (10)
#define BOS1921_FIFO_SIZE_BYTE (4096) //10KB FIFO buffer

static const uint16_t PLAY_RATE = _8_KSPS; //kSPS


/*****************  CONFIGURATION - EDITED BY USER *****************/
static const char* HAPTIC_STUDIO_WAVEFORM_EXPORT = "00020009001400230036004d0069008800aa00d000f901240152018101b201e50217024b027d02b002e00310033e0369039103b603d903f604100425043604420449044b0448044004330421040a03ee03ce03aa03820357032902f802c50290025a022401ed01b70182014f011d00ee00c2009a00760055003a00240013000700010001000700120023003900550076009c00c500f301240158018e01c70200023a027302ac02e40319034d037c03a803cf03f2040f042804390445044b0449044304340421040703e703c2039703690336030002c7028c0250021301d6019a0160012700f300c10096006d004c002f001a000a0002000100070014002800430064008b00b800e9011f0158019501d302140252029302d0030d0345037a03aa03d503fa0419043004410449044b04440435041f040203de03b30382034d031302d502950253021001ce018c014d011100d900a6007900520032001a000900020002000b001c00350056007f00ae00e3011d015c019e01e20227026d02b102f30332036d03a303d203fa041b04340444044b0449043d0429040c03e703ba0386034d030e02cb0285023e01f501ae0168012700e800b0007e005400310018000700010004001100280047007000a000d801160159019f01e90233027d02c7030c034f038a03c103ee041404300443044b0448043c0424040403d903a7036c032c02e6029c0250020301b6016c012500e300a8007400490027001000030001000b0020003f0068009b00d60117015f01ab01f90248029802e4032d037003ac03e0040b042b0441044b0448043b042103fd03ce03960356030f02c30273022201d00180013400ed00ad007600480025000d000100030010002a004f008000ba00fc0147019501e8023b028f02e0032d037403b303e8041404330446044b0444042f040e03e103a90368031f02d0027c022601d0017c012c00e200a10068003b001a000700000009001e0041007000aa00ef013a018d01e3023b029302e80338038103c103f70420043c044a0449043a041d03f203bb0379032e02db0284022a01d00178012500d80095005c00310012000300020011002f005a009300d70125017901d3022f028b02e40338038403c603fd04260440044b04460431040d03db039b035102fe02a5024801e9018c013400e3009c005f003100120002000300150037006700a600ef0143019d01fd025d02bc0316036903b203ee041d043c044a04470433040e03da0398034b02f30296023301d20172011800c800810049001f00080001000c00290057009400de0133019001f2025602b90316036d03b703f504230440044b0443042a03fd03c20377032302c4026001fa0196013600df009300540026000a0000000b00270056009600e3013c019e0204026c02d10330038603cf040904320447044a0437041303db0394033f02e0027a021001a8014400e800980057002700090001000c002d006000a400f7015501bc0227029102f8035703aa03ef04210441044b0440042103ed03a8035402f3028b021e01b2014a00eb0098005400240007000100110035006e00b80111017601e1025002bd0324038003d0040c043604490447042e03fe03bc03690308029e022e01be015300ef009a00540023000600020014003d007b00ca012a01930204027502e4034a03a403ee04230443044b043b041303d70386032702bc024a01d7016600ff00a4005b0025000700010014003f007f00d3013601a40218028d02fd036403bc0401043104480448042c03fa03b2035702ee027c02050190012200c0006e0032000c0001000f0036007600c9012e019e0215028d0300036903c204080435044a0444042403eb039b033a02ca025301d9016300f60099004f001c000300050023005a00a80109017901f1026d02e4035303b203fd043104490446042703ee039d033a02c7024d01d0015800ea008d004400150001000a002f006f00c5012f01a5022202a00317038203d9041b0441044b0437040703bd035d02ed027101f101750101009e0050001a0003";
/*******************************************************************/

typedef struct
{
    uint16_t data[BOS1921_FIFO_SIZE_BYTE];
    size_t contentSize;
    size_t index;
} FifoBuffer;

static FifoBuffer fifo;

static bool convertHexBlob(uint16_t* wave, size_t* length)
{
    uint16_t ramUseSize = strlen(HAPTIC_STUDIO_WAVEFORM_EXPORT) / 4;

    if (ramUseSize > BOS1921_FIFO_SIZE_BYTE || length == NULL || ramUseSize > *length)
    {
        return false;
    }

    hexStringToUint16Array(HAPTIC_STUDIO_WAVEFORM_EXPORT, wave, ramUseSize);
    *length = ramUseSize;

    return true;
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
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_MODE, PLAY_MODE_FIFO);
    //Set sampling rate
    initOK = initOK && registerWriteField(&bos1921RegistersFields.PLAY_SRATE, PLAY_RATE);


    /******************************************/
    /*** Create wave  and init fifo context ***/
    /******************************************/
    size_t bufferSize = sizeof(fifo.data);
    initOK = initOK && convertHexBlob(fifo.data, &bufferSize);
    fifo.contentSize = bufferSize;
    fifo.index = 0;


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

        uint16_t isEmpty;
        while (registerReadField(&bos1921RegistersFields.EMPTY, &isEmpty) && isEmpty != 1)
        {
        }

        //Disable output as the waveform is done playing
        registerWriteField(&bos1921RegistersFields.OE, 0);

        waitMs(MAIN_LOOP_DELAY_MS);
    }
}
