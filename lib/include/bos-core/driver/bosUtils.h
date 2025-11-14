/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>

#include "bosDriver.h"

#ifdef __cplusplus
extern "C" {
#endif

bool bosUtilsWhileStateNotEqual(const HapticDriver* driver, BosState expectedState, uint32_t timeoutInUs);

bool bosUtilsWhileStateNotIdle(const HapticDriver* driver, uint32_t timeoutInUs);

bool bosUtilsWhileFifoNotEmpty(const HapticDriver* driver, uint32_t timeoutInUs);

void bosUtilsVoltToBosFifoValue(const BosOutputDescriptor* outputDescriptor, const int16_t* dataIn, size_t length,
                                int16_t* dataOut);

void bosUtilsPcm16ToBosFifoValue(const BosOutputDescriptor* outputDescriptor, const int16_t* dataIn, size_t length,
                                 int16_t* dataOut);

void bosUtilsBosFifoValueToPcm16(const BosOutputDescriptor* outputDescriptor, const int16_t* dataIn, size_t length,
                                 int16_t* dataOut);

bool bosUtilsPcm16ToIcFifoValue(BosOutputDescriptor* outDescriptor, const int16_t* dataIn, size_t length,
                                int16_t* dataOut);

#ifdef __cplusplus
}
#endif
