/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>
#include <stm32g0xx_hal.h>
#include <stm32g0xx_hal_tim.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/hal/boreasTime.h"

#define TIMER_PRESCALER (3)
#define MICRO_SEC_TIMER_COUNT (16)
#define MILLI_SEC_TIMER_COUNT (MICRO_SEC_TIMER_COUNT * 1000)

static volatile uint64_t msCounter = 0;

static TIM_HandleTypeDef htim14;

/**
 * @brief This function handles TIM14 global interrupt.
 */
void TIM14_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim14);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    // Check which version of the timer triggered this callback and toggle LED
    if (htim == &htim14)
    {
        msCounter++;
    }
}

void TimerDelay_Init(void)
{
    htim14.Instance = TIM14;
    htim14.Init.Prescaler = TIMER_PRESCALER;
    htim14.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim14.Init.Period = MILLI_SEC_TIMER_COUNT;
    htim14.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim14.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    __HAL_RCC_TIM14_CLK_ENABLE();

    if (HAL_TIM_Base_Init(&htim14) != HAL_OK)
    {
        assert(false);
    }

    HAL_NVIC_SetPriority(TIM14_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(TIM14_IRQn);

    HAL_TIM_Base_Start_IT(&htim14);
}


/*
 * Public Section
 */
bool halTimeInit()
{
    TimerDelay_Init();

    return true;
}

uint64_t timeGetUsCounter(void)
{
    volatile uint64_t usBegin = (htim14.Instance->CNT / MICRO_SEC_TIMER_COUNT);
    volatile uint64_t value = (msCounter * 1000) + usBegin;
    volatile uint64_t usEnd = (htim14.Instance->CNT / MICRO_SEC_TIMER_COUNT);

    if (usEnd < usBegin)
    {
        value = (msCounter * 1000) + usEnd;
    }

    return value;
}

TimeStamp timeGet()
{
    return msCounter;
}

void timeWaitMs(uint32_t timeMs)
{
    uint64_t expectedCount = msCounter + timeMs;

    while (msCounter < expectedCount)
        ;
}

void timeWaitUs(uint32_t timeUs)
{
    uint64_t startingCount = timeGetUsCounter();

    volatile uint16_t endUs = startingCount % 1000 + timeUs % 1000;
    volatile uint64_t endMs = startingCount / 1000 + timeUs / 1000 + endUs / 1000;
    endUs %= 1000;

    while (endMs > msCounter)
        ;
    while (endUs * MICRO_SEC_TIMER_COUNT > (htim14.Instance->CNT) && endMs + 1 > msCounter)
        ;
}

uint64_t timeGetDeltaUs(uint64_t lastTimeUs, uint64_t currentTimeUs)
{
    return (currentTimeUs > lastTimeUs) ? (currentTimeUs - lastTimeUs) : 0;
}
