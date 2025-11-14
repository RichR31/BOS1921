/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef void* Semaphore;

typedef enum
{
    SemaphoreStatus_Ok,
    SemaphoreStatus_Error,
    SemaphoreStatus_Busy
} SemaphoreStatus;

Semaphore semCreate(uint32_t nGuard);

SemaphoreStatus semTake(Semaphore sem, uint32_t value, uint32_t timeOutMs);

SemaphoreStatus semGive(Semaphore sem);

bool semDelete(Semaphore sem);

