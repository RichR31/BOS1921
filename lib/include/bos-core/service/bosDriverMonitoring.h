/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/hal/boreasTime.h>
#include <boreasUtils/unitTest.h>
#include <bos-core/driver/bosDriver.h>

#ifndef BOS_DRIVER_MONITORING_INTERVAL_MS
#define BOS_DRIVER_MONITORING_INTERVAL_MS (1000)
#endif

typedef bool (*StatusGetError)(BosHandle handle, BosErrorMask* errorMask);
typedef bool (*StatusGetState)(BosHandle handle, BosState* state);
typedef bool (*StatusClearError)(BosHandle handle);

typedef struct
{
    StatusGetError getError;
    StatusGetState getState;
    StatusClearError clearError;
} StatusApi;

typedef struct
{
    BosErrorMask activeErrorsMask;
    BosErrorMask lastActiveErrorsMask;
    TimeStamp nextMonitoring;

    StatusApi statusApi;
} BosMonitor;

void bosDriverMonitoringRoutine(const BosHandle* handle, BosMonitor* bosMonitor, BosPowerState powerState,
                                bool forcePollIcErrors);

void bosDriverMonitoringSendEvent(const BosHandle* handle, BosMonitor* bosMonitor, BosErrorMask bosStatusMask);

UNIT_TEST_FUNCTION(void bosDriverMonitoringReset();)

UNIT_TEST_FUNCTION(void bosDriverMonitoringInjectBosErrorEvent(BosStatusEvent* event);)
