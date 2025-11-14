/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bosDriver.h>
#include <bos-core/driver/bosHandle.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    BOS_OUTPUT_EVENT_ID_HAPTIC_DONE = 0,
    BOS_OUTPUT_EVENT_ID_IC_ERROR = 1,
    BOS_OUTPUT_EVENT_ID_HAPTIC_STARTED = 2,
} BosOutputEventId;

typedef enum
{
    BOS_OUTPUT_ADDITIONAL_DATA_NOTHING = 0,
    BOS_OUTPUT_ADDITIONAL_DATA_MAX_CURRENT = 1,
} BosOutputAdditionalDataType;

typedef union
{
    uint16_t maxCurrentMilliAmp;
} BosOutputAdditionalData;

typedef struct
{
    BosHandle handle;
    const ChannelId channelId;
    BosOutputAdditionalDataType additionalDataType;
    BosOutputAdditionalData additionalData;
} BosOutputEvent;

#ifdef __cplusplus
}
#endif
