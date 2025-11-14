/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/hal/boreasTime.h"
#include "stm32h5xx_hal.h"
#include "stm32h5xx_hal_tim.h"

static volatile uint64_t msCounter = 0;
static TIM_HandleTypeDef htim6;

/**
 * @brief This function handles TIM6global interrupt.
 */
void TIM6_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim6);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    if (htim == &htim6)
    {
        msCounter++;
    }
}


/*
 * Public Section
 */
bool halTimeInit()
{
    __HAL_RCC_TIM6_CLK_ENABLE();

    htim6.Instance = TIM6;
    htim6.Init.Prescaler = (HAL_RCC_GetPCLK1Freq() / 1000000) - 1;
    htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim6.Init.Period = 1000 - 1;
    htim6.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    htim6.Init.RepetitionCounter = 0;

    if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
    {
        assert("TIM init failed");
    }

    TIM_MasterConfigTypeDef sMasterConfig = {0};

    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
    {
        assert("TIM init failed");
    }

    HAL_NVIC_SetPriority(TIM6_IRQn, 1, 0);
    HAL_NVIC_ClearPendingIRQ(TIM6_IRQn);
    HAL_NVIC_EnableIRQ(TIM6_IRQn);
    HAL_TIM_Base_Start_IT(&htim6);

    return true;
}

uint64_t timeGetUsCounter(void)
{
    volatile uint64_t usBegin = htim6.Instance->CNT;
    volatile uint64_t value = (msCounter * 1000) + usBegin;
    volatile uint64_t usEnd = htim6.Instance->CNT;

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
    while (endUs > (htim6.Instance->CNT + 1) && endMs + 1 > msCounter)
        ;
}

uint64_t timeGetDeltaUs(uint64_t lastTimeUs, uint64_t currentTimeUs)
{
    return (currentTimeUs > lastTimeUs) ? (currentTimeUs - lastTimeUs) : 0;
}
