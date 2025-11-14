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


#include "bos1921.h"

#include <boreasUtils/data.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "simplifiedBsp.h"


// I2C address
#define ADDRESS_I2C (0x44 << 1)

#define CHIP_ID_REGISTER_BOS1921_ID (0x0781)

// Delays and retry limits
#define RESET_DELAY_MS (500)
#define VERIFY_CHIP_ID_RETRY_DELAY_MS (100)
#define RESET_RETRY_COUNT (10)
#define VERIFY_CHIP_ID_RETRY_COUNT (10)

// Utility functions (Synthesis mode)
#define RAM_LAST_ADDRESS (BOS1921_RAM_SIZE - 1)
#define MAX_NB_OF_WAVES ((SLICE_BLOCK_START_ADDRESS) / NBR_OF_WORDS_IN_SLICE_OR_WAVE_BLOCK)
#define MAX_NB_OF_SLICES ((RAM_LAST_ADDRESS - SLICE_BLOCK_START_ADDRESS) / NBR_OF_WORDS_IN_SLICE_OR_WAVE_BLOCK)
#define HALF_CYCLE_BIT (0x01 << 1)
#define PHASE_180_BIT (0x01)
#define MODE_SHIFT (2)
#define MODE_MASK (0xC)
#define CONTINUOUS_BIT (0x01 << 4)
#define AMPLITUDE_MAX_VALUE (4095.0)
#define BOS1921_OUT_PEAK_TO_PEAK_VOLTAGE_MILLI_VOLT (190000.0)
#define FREQUENCY_RESOLUTION_MILLI_HZ (3900)
#define MAX_FREQUENCY_MILLI_HZ (FREQUENCY_RESOLUTION_MILLI_HZ * 0xFF)

#define COMM_REGISTER_DEFAULT_VALUE (0x1E)

static uint16_t last_comm_register_value = COMM_REGISTER_DEFAULT_VALUE;

static void addWord(uint8_t* buffer, const uint16_t word, size_t* bufferIndex)
{
    htoBe16(word, &buffer[*bufferIndex]);
    *bufferIndex += 2;
}

uint32_t getSamplingRateFromEnum(Bos1921SamplingRate rate)
{
    switch (rate)
    {
        case _1024_KSPS:
            return 1024 * 1000;
        case _512_KSPS:
            return 512 * 1000;
        case _256_KSPS:
            return 256 * 1000;
        case _128_KSPS:
            return 128 * 1000;
        case _64_KSPS:
            return 64 * 1000;
        case _32_KSPS:
            return 32 * 1000;
        case _16_KSPS:
            return 16 * 1000;
        case _8_KSPS:
            return 8 * 1000;
        default:
            return 0;
    }
}

/******************************************/
/****** Register access functions *********/
/******************************************/

bool registerRead(RegisterAddress address, uint16_t* value)
{
    if (!value || address > BOS1921_ADDRESS_INT_STATUS_REG)
    {
        return false;
    }
    encodeFieldValueIntoRegister(&bos1921RegistersFields.RDADDR, address, &last_comm_register_value);

    bool res = registerWrite(BOS1921_ADDRESS_COMM_REG, last_comm_register_value);

    uint16_t rxValue = 0;
    res = res && i2cRead(ADDRESS_I2C, &rxValue, sizeof(rxValue));

    if (res)
    {
        *value = beToH16((uint8_t*)&rxValue);

        if (address == BOS1921_ADDRESS_COMM_REG)
        {
            last_comm_register_value = *value;
        }
    }
    return res;
}

bool registerReadField(const RegisterFieldDefinition* fieldDefinition, uint16_t* value)
{
    if (!fieldDefinition || !value)
    {
        return false;
    }

    uint16_t regValue = 0;

    bool res = registerRead(fieldDefinition->address, &regValue);
    return res && decodeFieldValueFromRegister(fieldDefinition, regValue, value);
}

bool registerWrite(RegisterAddress address, uint16_t value)
{
    if (address > BOS1921_ADDRESS_COMM_REG)
    {
        return false;
    }

    if (address == BOS1921_ADDRESS_COMM_REG)
    {
        last_comm_register_value = value;
    }

    uint8_t txData[3];

    txData[0] = address;
    htoBe16(value, &txData[1]);

    return i2cWrite(ADDRESS_I2C, txData, 3);
}

bool registerWriteField(const RegisterFieldDefinition* field, uint16_t value)
{
    if (!field)
    {
        return false;
    }

    uint16_t regValue = 0;

    bool res = registerRead(field->address, &regValue);
    res = res && encodeFieldValueIntoRegister(field, value, &regValue);
    res = res && registerWrite(field->address, regValue);

    return res;
}

bool decodeFieldValueFromRegister(const RegisterFieldDefinition* fieldDefinition, uint16_t registerValue,
                                  uint16_t* fieldValue)
{
    if (!fieldDefinition || !fieldValue)
    {
        return false;
    }

    *fieldValue = (registerValue >> fieldDefinition->pos) & ((1 << fieldDefinition->size) - 1);

    return true;
}

bool encodeFieldValueIntoRegister(const RegisterFieldDefinition* fieldDefinition, uint16_t fieldValue,
                                  uint16_t* regValue)
{
    if (!fieldDefinition || !regValue)
    {
        return false;
    }

    const uint16_t fieldMask = ((1 << fieldDefinition->size) - 1) << fieldDefinition->pos;
    *regValue = (*regValue & ~fieldMask) | ((fieldValue << fieldDefinition->pos) & fieldMask);

    return true;
}

/******************************************/
/************ General functions ***********/
/******************************************/

bool verifyChipId()
{
    uint16_t chipId = 0;

    if (registerReadField(&bos1921RegistersFields.CHIP_ID, &chipId))
    {
        return chipId == CHIP_ID_REGISTER_BOS1921_ID;
    }

    return false;
}

bool i2cCheck()
{
    // Verify Chip ID to wake up IC, also serves as a check for the I2C communication
    bool res = false;

    for (uint8_t i = 0; i < VERIFY_CHIP_ID_RETRY_COUNT; i++)
    {
        if (verifyChipId())
        {
            res = true;
            break;
        }
        waitMs(VERIFY_CHIP_ID_RETRY_DELAY_MS);
    }

    return res;
}


/*
 * Trigger a soft reset and wait for the IC to be ready
 */
bool softReset()
{
    if (registerWriteField(&bos1921RegistersFields.RST, 1))
    {
        last_comm_register_value = COMM_REGISTER_DEFAULT_VALUE;

        for (uint8_t i = 0; i < RESET_RETRY_COUNT; i++)
        {
            waitMs(RESET_DELAY_MS);

            // Dummy write to wake up IC
            if (i2cCheck())
            {
                uint16_t value = 0;
                if (registerReadField(&bos1921RegistersFields.RST, &value) && value == 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}


/******************************************/
/************** Wfs commands **************/
/******************************************/

/*
 * RAM access command (WFS Command interpreter)
 */
bool wfsRamAccessWrite(uint16_t* data, uint16_t length, uint16_t startAddress)
{
    // Check if the input parameters are valid
    bool res = length % 3 == 0 && (startAddress + length) < RAM_LAST_ADDRESS ? true : false;

    uint8_t ramAccessCmd[11];

    // Loop Ram Access Write command until all data is written
    for (uint16_t i = 0; res && i < length; i += 3)
    {
        size_t index = 0;
        ramAccessCmd[index++] = BOS1921_ADDRESS_REFERENCE_REG;
        addWord(ramAccessCmd, 0x0001, &index);
        addWord(ramAccessCmd, startAddress, &index);

        for (uint16_t j = 0; j < 3; j++)
        {
            addWord(ramAccessCmd, *data, &index);
            data++;
        }

        startAddress += 3;

        res = i2cWrite(ADDRESS_I2C, ramAccessCmd, DATA_ARRAY_LENGTH(ramAccessCmd));
    }

    return res;
}


/*
 * RAM synthesis command (WFS Command interpreter)
 */
bool wfsSynthesizerCmd(uint8_t startWave, uint8_t endWave, bool relativeOffset, bool stopBit, bool nextWaveform,
                       bool nextSlice, bool repeat)
{
    // Data buffer to write over I2C
    uint8_t ramSynthCmd[5];
    size_t index = 0;

    ramSynthCmd[index++] = BOS1921_ADDRESS_REFERENCE_REG;
    addWord(ramSynthCmd, 0x0012, &index);
    addWord(ramSynthCmd,
            ((endWave & 0x0F) << 12) | ((startWave & 0x0F) << 8) | (relativeOffset ? 1 << 4 : 0) |
                (stopBit ? 1 << 3 : 0) | (nextWaveform ? 1 << 2 : 0) | (nextSlice ? 1 << 1 : 0) | (repeat ? 1 : 0),
            &index);

    return i2cWrite(ADDRESS_I2C, ramSynthCmd, index);
}


/*
 * RAM playback command (WFS Command interpreter)
 */
bool wfsRamPlaybackCmd(uint16_t startAddress, uint16_t endAddress, uint16_t repeatAddress, bool repeat)
{
    uint8_t ramPlaybackCmd[7];
    size_t index = 0;
    // Register to write to
    ramPlaybackCmd[index++] = BOS1921_ADDRESS_REFERENCE_REG;

    addWord(ramPlaybackCmd, 0x0013, &index);
    addWord(ramPlaybackCmd, (repeat ? 1 << 15 : 0) | (startAddress & 0x1F) << 10 | (endAddress & 0x3FF), &index);
    addWord(ramPlaybackCmd, (startAddress & 0x3E0) << 5 | (repeatAddress & 0x3FF), &index);

    return i2cWrite(ADDRESS_I2C, ramPlaybackCmd, index);
}


/*
 * Burst RAM write command (WFS Command interpreter)
 */
bool wfsBurstRamWriteCmd(uint16_t* data, uint16_t length, uint16_t startAddress)
{
    bool res = data != NULL && length > 0 && startAddress + length < BOS1921_RAM_SIZE;
    if (!res)
    {
        return false;
    }

    // Data buffer to write over I2C
    uint8_t* burstRamWriteCmd = calloc(7 + length * sizeof(data[0]), sizeof(uint8_t));
    if (burstRamWriteCmd == NULL)
    {
        return false;
    }

    size_t index = 0;
    burstRamWriteCmd[index++] = BOS1921_ADDRESS_REFERENCE_REG;

    addWord(burstRamWriteCmd, 0x0014, &index);
    addWord(burstRamWriteCmd, startAddress, &index);
    addWord(burstRamWriteCmd, length, &index);

    // Data to write in RAM
    for (uint16_t i = 0; i < length; i++)
    {
        addWord(burstRamWriteCmd, data[i], &index);
    }

    res = i2cWrite(ADDRESS_I2C, burstRamWriteCmd, index);

    free(burstRamWriteCmd);

    return res;
}


/******************************************/
/************ Utility functions ***********/
/******************************************/

/*
 * Encode slices in format required for Synthesizer mode
 */
bool encodeSlice(uint16_t* encodedSlice, const Slice* slice, uint16_t nbOfSlices)
{
    // Check if the input parameters are valid
    if (!encodedSlice || !slice || nbOfSlices > MAX_NB_OF_SLICES || nbOfSlices == 0)
    {
        return false;
    }

    size_t index = 0;

    // Loop through all slices to encode them
    for (uint16_t i = 0; i < nbOfSlices; i++)
    {
        // Verify the frequency is within the 8-bit limit
        if (slice->mHzFreq > MAX_FREQUENCY_MILLI_HZ)
        {
            return false;
        }

        // Calculate corresponding register values
        const uint8_t frequencyRegister = (uint8_t)(slice[i].mHzFreq / FREQUENCY_RESOLUTION_MILLI_HZ);
        const uint16_t amplitudeRegister =
            (uint16_t)(slice[i].mVAmp * AMPLITUDE_MAX_VALUE / BOS1921_OUT_PEAK_TO_PEAK_VOLTAGE_MILLI_VOLT) *
            (slice->mode != SLICE_MODE_BIPOLAR ? 2 : 1);

        // Encode slice to 3 word block format
        encodedSlice[index++] = amplitudeRegister;
        encodedSlice[index++] = ((slice[i].cycles & 0xFF) << 8) | (frequencyRegister & 0xFF);
        encodedSlice[index++] =
                (slice[i].continuous ? (1 << 12) : 0x00) | ((slice[i].mode) << 10) |
                    (slice[i].halfCycle ? 1 << 9 : 0x00) | (slice[i].phase180 ? 1 << 8 : 0x00) |
                    (slice[i].shapeUp << 4) | slice[i].shapeDown;
    }

    return true;
}

/*
 * Encode waves in format required for Synthesizer mode
 */
bool encodeWave(uint16_t* encodedWave, const WaveSynthesizer* waveSynthesizer, uint8_t nbOfWaves)
{
    // Check if the input parameters are valid
    if (!encodedWave || !waveSynthesizer || nbOfWaves > MAX_NB_OF_WAVES)
    {
        return false;
    }

    size_t index = 0;
    // Loop through all waves to encode them
    for (uint8_t i = 0; i < nbOfWaves; i++, waveSynthesizer++)
    {
       encodedWave[index++] = SLICE_BLOCK_START_ADDRESS + waveSynthesizer->firstSliceIndex * NBR_OF_WORDS_IN_SLICE_OR_WAVE_BLOCK,
       encodedWave[index++] = SLICE_BLOCK_START_ADDRESS + (waveSynthesizer->firstSliceIndex + waveSynthesizer->nbSlices) * NBR_OF_WORDS_IN_SLICE_OR_WAVE_BLOCK - 1;
       encodedWave[index++] = waveSynthesizer->count;
    }

    return true;
}

/*
 * Convert voltage (uV) to reference value
 */
uint16_t volt2Reference(int32_t uVolt)
{
    const int16_t reference = uVolt / 54519; // * 0x7FF / 31 / 3600000;
    const uint16_t referenceOut = reference;

    return referenceOut & 0x0FFF;
}
