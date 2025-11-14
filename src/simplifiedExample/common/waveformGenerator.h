/*
* All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include <stddef.h>
#include <stdint.h>

#include "bos1921.h"


/**
 * @brief Generate a sine wave starting from 0 and ending at 0
 *
 * Make sure the input parameters are valid, this function is a simple example and does not handle all cases. For
 * example, minimum and maximum voltage should be within the limit of the piezo used.
 *
 * @param[out] buffer The buffer to store the generated sine wave
 * @param[in] bufferInputMaxLength The maximum length of the buffer
 * @param[in] maxV Max volatage of the sine wave
 * @param[in] minV Min voltage of the sine wave
 * @param[in] freqHz Frequency of the sine wave
 *
 * @param[in] samplingRate The sampling rate use to generate and play the sine wave
 *
 * @return The number of points generated or 0 if an error occurred
 */
size_t generateSinWave(uint16_t* buffer, size_t bufferInputMaxLength, int16_t maxV, int16_t minV, uint16_t freqHz, Bos1921SamplingRate samplingRate);