/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "bosStreamFactory.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Create a BosStream to generate a sine wave.
 *
 * @note Once created, the BosStream must be released using the function pointer close in the BosStream structure.
 *
 * @param slice[in]                 Slice describing the wave.
 * @param samplingRateInKHz[in]     Sampling rate in kHz at which the stream will be read.
 * @param outputDescriptor[in]      Description of the characteristics of the output used to play the stream.
 *
 * @return A pointer to the BosStream (or null if the BosStream can't be created)
 */
const BosStream* sineStreamCreateWithSlice(const Slice* slice, const uint16_t samplingRateInKHz,
                                           const BosOutputDescriptor* outputDescriptor);

/**
 * Create a BosStream to generate a sine wave.
 *
 * @note Once created, the BosStream must be released using the function pointer close in the BosStream structure.
 *
 * @param[in] mvMin                 Voltage minimum of the wave in milli volts.
 * @param[in] mvMax                 Voltage maximum of the wave in milli volts.
 * @param[in] frequency             Frequency of the wave in Hz.
 * @param[in] nbCycle               Number of cycle to play.
 * @param[in] samplingRateInKHz     Sampling rate in kHz at which the stream will be read.
 * @param[in] outputDescriptor      Description of the characteristics of the output used to play the stream.
 *
 * @return A pointer to the BosStream (or null if the BosStream can't be created)
 */
const BosStream* sineStreamCreate(int32_t mvMin, int32_t mvMax, uint32_t frequency, uint32_t nbCycle,
                                  const uint16_t samplingRateInKHz, const BosOutputDescriptor* outputDescriptor);

#ifdef __cplusplus
}
#endif
