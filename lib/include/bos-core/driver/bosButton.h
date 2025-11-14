/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once


#ifdef __cplusplus
extern "C" {
#endif

#include <bos-core/driver/bosHandle.h>

typedef enum
{
    BOS_BUTTON_EVENT_ID_STATE_CHANGED,
} BosButtonEventId;

typedef enum
{
    BOS_BUTTON_STATE_RELEASED = 0,
    BOS_BUTTON_STATE_PRESSED,
} BosButtonState;

typedef struct
{
    BosHandle handle;
    uint8_t inputIndex;
    BosButtonState state;
} BosButtonEventData;

#ifdef __cplusplus
}
#endif
