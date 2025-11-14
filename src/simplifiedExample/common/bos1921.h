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


#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "bos1921Registers.h"


#define ARRAY_SIZE(a) (sizeof(a) / sizeof(*a))

#define NBR_OF_BYTES_IN_SLICE_OR_WAVE_BLOCK (6)
#define NBR_OF_WORDS_IN_SLICE_OR_WAVE_BLOCK (NBR_OF_BYTES_IN_SLICE_OR_WAVE_BLOCK / sizeof(uint16_t))

#define SLICE_BLOCK_START_ADDRESS (0x002D)
#define WAVE_BLOCK_START_ADDRESS (0x0000)

#define BOS1921_RAM_SIZE (1024)

#define MAX_AMPLITUDE (95) // V
#define MIN_AMPLITUDE (-95) // V

typedef enum
{
    PLAY_MODE_DIRECT = 0,
    PLAY_MODE_FIFO = 1,
    PLAY_MODE_RAM = 2,
    PLAY_MODE_SYNTHESIZER = 3,
} Bos1921PlayMode;

typedef enum
{
    _1024_KSPS = 0,
    _512_KSPS = 1,
    _256_KSPS = 2,
    _128_KSPS = 3,
    _64_KSPS = 4,
    _32_KSPS = 5,
    _16_KSPS = 6,
    _8_KSPS = 7,
} Bos1921SamplingRate;

uint32_t getSamplingRateFromEnum(Bos1921SamplingRate rate);

#define PLAYST_FIFO_IS_NOT_EMPTY (0)
#define PLAYST_FIFO_IS_EMPTY (1)
#define PLAYST_WAVEFORM_IS_NOT_DONE (0)
#define PLAYST_WAVEFORM_IS_DONE (1)

/******************************************/
/****** Register access functions *********/
/******************************************/

/**
 * @Brief Read a register from the BOS1921
 *
 * @param[in]   address   The address of the register to read
 * @param[out]  value     A pointer to the variable where the value of the register will be stored
 *
 * @return True on success, false on failure
 */
bool registerRead(RegisterAddress address, uint16_t* value);

/**
 * @Brief Read a field from a register
 *
 * Reads the register containing the field, extracts the field value and stores it in the value variable.
 *
 * @param[in]  fieldDefinition   The definition of the field to read
 * @param[out] value             A pointer to the variable where the value of the field will be stored
 *
 * @return True on success, false on failure
 */
bool registerReadField(const RegisterFieldDefinition* fieldDefinition, uint16_t* value);

/**
 * @Brief Write a value to a register
 *
 * @param[in] address   The address of the register to write
 * @param[in] value     The value to write to the register
 *
 * @return True on success, false on failure
 */
bool registerWrite(RegisterAddress address, uint16_t value);

/**
 * @Brief Write a value to a field in a register
 *
 * Reads the register containing the field, updates the field value and writes the register back. (Read-Modify-Write)
 *
 * @param[in] field   The definition of the field to write
 * @param[in] value   The value to write to the field
 *
 * @return True on success, false on failure
 */
bool registerWriteField(const RegisterFieldDefinition* field, uint16_t value);

/**
 * @Brief Extract the value of a field from a register
 *
 * @param[in]  field         The field definition
 * @param[in]  regValue      The register value
 * @param[out] fieldValue    The value of the field (decoded from the regValue)
 *
 * @return True on success, false on failure
 */
bool decodeFieldValueFromRegister(const RegisterFieldDefinition* field, uint16_t regValue, uint16_t* fieldValue);

/**
 * @Brief Encode the value of a field into a register
 *
 * @param[in]      field       The field definition
 * @param[in]      fieldValue  The value of the field
 * @param[in, out] reg         The register value (encoded with the fieldValue)
 *
 * @return True on success, false on failure
 */
bool encodeFieldValueIntoRegister(const RegisterFieldDefinition* field, uint16_t fieldValue, uint16_t* reg);

/******************************************/
/************ General functions ***********/
/******************************************/


/**
 * @brief Read the chip ID from the BOS1921 and verify it
 *
 * @return True on success, false on failure
 */
bool verifyChipId();


/**
 * @brief Same as verifyChipId but the function performs some retries (VERIFY_CHIP_ID_RETRY_COUNT) in case of failure
 *
 * @return True on success, false on failure
 */
bool i2cCheck();

/**
 * @brief Perform a soft reset of the BOS1921
 *
 * @return True on success, false on failure
 */
bool softReset();

/**
 * @brief Return the voltage reference value for a given voltage in microvolts

 * @param[in] uVolt The voltage in microvolts
 *
 * @return The voltage reference value (12 bits) that can be written to the BOS1921 that is equivalent to voltage parameter received.
 */
uint16_t volt2Reference(int32_t uVolt);

/******************************************/
/************** Wfs commands **************/
/******************************************/

bool wfsRamAccessWrite(uint16_t* data, uint16_t length, uint16_t startAddress);
bool wfsSynthesizerCmd(uint8_t startWave, uint8_t endWave, bool relativeOffset, bool stopBit, bool nextWaveform, bool nextSlice, bool repeat);
bool wfsRamPlaybackCmd(uint16_t startAddress, uint16_t endAddress, uint16_t repeatAddress, bool repeat);
bool wfsBurstRamWriteCmd(uint16_t* data, uint16_t length, uint16_t startAddress);


/******************************************/
/************ Utility functions ***********/
/******************************************/

/*
 * This section is used to encode slices and waves to be written in the RAM in the format
 * required by the synthesizer mode.
 */

typedef enum
{
    SHAPE_UP_DOWN_0_MS = 0,
    SHAPE_UP_DOWN_32_MS = 1,
    SHAPE_UP_DOWN_64_MS = 2,
    SHAPE_UP_DOWN_96_MS = 3,
    SHAPE_UP_DOWN_128_MS = 4,
    SHAPE_UP_DOWN_160_MS = 5,
    SHAPE_UP_DOWN_192_MS = 6,
    SHAPE_UP_DOWN_224_MS = 7,
    SHAPE_UP_DOWN_256_MS = 8,
    SHAPE_UP_DOWN_512_MS = 9,
    SHAPE_UP_DOWN_768_MS = 10,
    SHAPE_UP_DOWN_1024_MS = 11,
    SHAPE_UP_DOWN_1280_MS = 12,
    SHAPE_UP_DOWN_1536_MS = 13,
    SHAPE_UP_DOWN_1792_MS = 14,
    SHAPE_UP_DOWN_2048_MS = 15
} SliceShapeUpShapeDown;

typedef enum
{
    SLICE_MODE_BIPOLAR = 0,
    SLICE_MODE_UNIPOLAR_POSITIVE = 1,
    SLICE_MODE_UNIPOLAR_NEGATIVE = 3
} SliceMode;


typedef struct
{
    float mVAmp; //mV amplitude
    uint8_t cycles; //Number of full cycles
    float mHzFreq; //mHz frequency
    bool continuous;
    SliceMode mode; //Mode of operation : BIPOLAR_WAVE, UNIPOLAR_POSITIVE_WAVE, UNIPOLAR_NEGATIVE_WAVE
    bool halfCycle;
    bool phase180;
    SliceShapeUpShapeDown shapeUp; //Period added at the beginning as a ramp up (0x0 to 0xF, refer to datasheet)
    SliceShapeUpShapeDown shapeDown; //Period added at the end in as a ramp down (0x0 to 0xF, refer to datasheet)
} Slice;

typedef struct
{
    const Slice* slices; //Array of slices
    uint16_t firstSliceIndex; //First slice in (Slice) array to include in the wave
    uint16_t nbSlices; //Number of subsequent slices to include in the wave
    uint16_t count; //Number of times to repeat the wave
} WaveSynthesizer;


bool encodeSlice(uint16_t* encodedSlice, const Slice* slice, uint16_t nbOfSlices);
bool encodeWave(uint16_t* encodedWave, const WaveSynthesizer* WaveSynthesizer, uint8_t nbOfWaves);
