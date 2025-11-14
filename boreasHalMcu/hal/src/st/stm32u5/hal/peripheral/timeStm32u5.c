/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/hal/boreasTime.h"
#include "stm32u5xx_hal.h"
#include "stm32u5xx_hal_tim.h"

static volatile uint64_t msCounter = 0;
static TIM_HandleTypeDef htim2;

/**
 * @brief This function handles TIM14 global interrupt.
 */
void TIM2_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim2);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    // Check which version of the timer triggered this callback and toggle LED
    if (htim == &htim2)
    {
        msCounter++;
    }
}

/*
 * Public Section
 */
bool halTimeInit()
{
    __HAL_RCC_TIM2_CLK_ENABLE();

    htim2.Instance = TIM2;
    htim2.Init.Prescaler = (HAL_RCC_GetHCLKFreq() / 1000000) - 1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 1000 - 1;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    htim2.Init.RepetitionCounter = 0;

    if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
    {
        assert("TIM init failed");
    }

    HAL_NVIC_SetPriority(TIM2_IRQn, 1, 0);
    HAL_NVIC_ClearPendingIRQ(TIM2_IRQn);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
    HAL_TIM_Base_Start_IT(&htim2);

    return true;
}

uint64_t timeGetUsCounter(void)
{
    volatile uint64_t usBegin = htim2.Instance->CNT;
    volatile uint64_t value = (msCounter * 1000) + usBegin;
    volatile uint64_t usEnd = htim2.Instance->CNT;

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
    while (endUs > (htim2.Instance->CNT + 1) && endMs + 1 > msCounter)
        ;
}

uint64_t timeGetDeltaUs(uint64_t lastTimeUs, uint64_t currentTimeUs)
{
    return (currentTimeUs > lastTimeUs) ? (currentTimeUs - lastTimeUs) : 0;
}
