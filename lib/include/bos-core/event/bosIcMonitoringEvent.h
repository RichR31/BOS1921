/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bosDriver.h>

typedef enum
{
    BOS_IC_MONITORING_EVENT_CHANGED,
    BOS_IC_MONITORING_EVENT_DISABLED,
    BOS_IC_MONITORING_EVENT_ENABLED,
} BosIcMonitoringEventType;

typedef struct
{
    const BosHandle* handle;
    uint8_t channelMask;

    BosError activeErrors[BOS_ERROR_LENGTH];
    size_t nbrActiveErrors;
    BosErrorMask activeErrorsMask;

    BosError lastActiveErrors[BOS_ERROR_LENGTH];
    size_t nbrLastActiveErrors;
    BosErrorMask lastActiveErrorsMask;
} BosIcMonitoringChangedEvent;

typedef struct
{
    const BosHandle* handle;
} BosIcMonitoringDisabledEvent;

typedef struct
{
    const BosHandle* handle;
} BosIcMonitoringEnabledEvent;
