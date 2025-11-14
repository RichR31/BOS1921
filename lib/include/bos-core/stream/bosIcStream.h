/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once


#include "bos-core/driver/bosDriver.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    STREAM_DATA_FORMAT_BOS_IC_FIFO = 0,
    STREAM_DATA_FORMAT_PCM16,
} StreamDataFormat;


/**
 * Create a BosStream to read data points from a byte array that contains BOS IC format data.
 *
 * @note Once created, the stream must be released using the function pointer close in the BosStream structure.
 *
 * @param data              Pointer to the byte array containing the BOS IC data.
 * @param length            Length of the byte array.
 * @param amplitudePercent  Amplitude of the wave in percent.
 * @param samplingRateInKHz Sampling rate in kHz at which the stream will be read.
 * @param targetOutput      Description of the characteristics of the output used to play the stream.
 * @param streamDataFormat  Format of the data in the byte array.
 *
 * @return A pointer to the BosStream (or null if the BosStream can't be created)
 */
const BosStream* bosIcStreamCreate(const uint16_t* data, const size_t length, uint8_t amplitudePercent,
                                   const uint16_t samplingRateInKHz, const BosOutputDescriptor* targetOutput,
                                   StreamDataFormat streamDataFormat);


#ifdef __cplusplus
}
#endif
