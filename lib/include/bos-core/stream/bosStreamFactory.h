/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <bos-core/bosDef.h>

#include "bos-core/driver/bosDriver.h"
#include "bosStream.h"

#ifndef NBR_SLICE_PER_FEEDBACK
#define NBR_SLICE_PER_FEEDBACK (0)
#endif

typedef enum
{
    SLICE_TYPE_CONSTANT_VALUE = 0,
    SLICE_TYPE_SINE,
    SLICE_TYPE_DATA_BUFFER_PCM16 = 3,
    SLICE_TYPE_DATA_BUFFER_IC_FIFO
} SliceType;

typedef struct
{
    int32_t mvMin;
    int32_t mvMax;
    uint32_t frequency;
} SineSlice;

typedef struct
{
    int32_t valueInMilliV;
    uint32_t periodInMicroSec;
} ConstantValueSlice;

typedef struct
{
    const uint16_t* data;
    size_t size;
    uint8_t amplitudePercent;
} DataBufferSlice;

typedef union
{
    ConstantValueSlice constantValue;
    SineSlice sine;
    DataBufferSlice dataBuffer;
} SliceParams;

typedef struct
{
    SliceType type;
    uint32_t nbCycle;
    SliceParams params;
} Slice;

typedef struct
{
    Slice slice[NBR_SLICE_PER_FEEDBACK];
    size_t nbrSlice;
    uint32_t repeatCycle;
    uint32_t samplingRateInKHz;
} SliceFeedback;

/**
 * @brief Creates BosStream instance able to return the samples that represent the wave described in the Slice array.
 *
 * @note Once created, the stream must be released using the function pointer close in the BosStream structure
 *
 * @param sliceFeedback[in]         The feedback to play.
 * @param outputDescriptor[in]      Description of the characteristics of the output used to play the stream.
 *
 * @return Returns a valid instance of BosStream, in case of failure returns NULL.
 */
const BosStream* createBosStreamFromSliceFeedback(const SliceFeedback* sliceFeedback,
                                                  const BosOutputDescriptor* outputDescriptor);

#ifdef __cplusplus
}
#endif
