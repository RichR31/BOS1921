/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once
#include "bos-core/driver/bosDriver.h"
#include "bos-core/driver/bosError.h"

typedef enum
{
    BOS_STATUS_EVENT_ID = 0,
    BOS_STATUS_ENTER_SLEEP_EVENT_ID,
    BOS_STATUS_IS_SLEEPING_EVENT_ID,
    BOS_STATUS_IS_WAKEUP_EVENT_ID,
} BosStatusEventId;

typedef struct
{
    BosHandle handle;
    BosErrorMask errorMask;
} BosStatusEvent;

typedef struct
{
    BosHandle handle;
} BosStatusPowerStateEvent;
