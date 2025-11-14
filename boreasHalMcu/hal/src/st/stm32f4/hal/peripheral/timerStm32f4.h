/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasUtils/unitTest.h"
#include "stm32f4xx_hal_cortex.h"
#include "stm32f4xx_hal_tim.h"

typedef enum
{
    TimerStopped,
    TimerRunning
} TimerInitialState;

typedef void (*TimerElapsedCb)(void* cbContext);
TIM_HandleTypeDef* timerHalInit(TIM_TypeDef* instance);
int32_t timerHalStart(TIM_HandleTypeDef* htim, TimerElapsedCb cb, void* cbContext);
int32_t timerHalStop(TIM_HandleTypeDef* htim);
int32_t timerHalSetPeriod(TIM_HandleTypeDef* htim, uint32_t periodUs);

UNIT_TEST_FUNCTION(void timerHalCleanUp(void);)
