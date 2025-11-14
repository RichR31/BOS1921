/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>

#include "boreasHalMcu/hal/boreasTime.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_tim.h"

static volatile uint64_t msCounter = 0;
static TIM_HandleTypeDef htim7;

/**
 * @brief This function handles TIM7 global interrupt.
 */
void TIM7_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim7);
}

static void incrementMs(TIM_HandleTypeDef* htim)
{
    // Remove unused parameter warning
    (void)htim;

    msCounter++;
}

bool halTimeInit(void)
{
    htim7.Instance = TIM7;
    htim7.Init.Prescaler = (HAL_RCC_GetHCLKFreq() / 1000000) - 1; // Give a 1 MHz timer
    htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim7.Init.Period = 1000 - 1; // Interrupt called every 1000 micro
    htim7.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1; // for a HCLK at 96MHz
    htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    htim7.Init.RepetitionCounter = 0;

    if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
    {
        assert("TIM init failed");
    }
    if (HAL_TIM_RegisterCallback(&htim7, HAL_TIM_PERIOD_ELAPSED_CB_ID, incrementMs) != HAL_OK)
    {
        assert("TIM register callback failed");
    }

    TIM_MasterConfigTypeDef sMasterConfig = {0};
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
    {
        assert("TIM Master mode configuration failed");
    }
    __HAL_RCC_TIM7_CLK_ENABLE();
    HAL_NVIC_SetPriority(TIM7_IRQn, 1, 0);
    HAL_NVIC_ClearPendingIRQ(TIM7_IRQn);
    HAL_NVIC_EnableIRQ(TIM7_IRQn);
    HAL_TIM_Base_Start_IT(&htim7);

    return true;
}

/*
 * Public Section
 */

uint64_t timeGetUsCounter(void)
{
    volatile uint64_t usBegin = htim7.Instance->CNT;
    volatile uint64_t micro = (msCounter * 1000) + usBegin;
    volatile uint64_t usEnd = htim7.Instance->CNT;

    if (usEnd < usBegin)
    {
        micro = (msCounter * 1000) + usEnd;
    }

    return micro;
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
    while (endUs > (htim7.Instance->CNT + 1) && endMs + 1 > msCounter)
        ;
}

uint64_t timeGetDeltaUs(uint64_t lastTimeUs, uint64_t currentTimeUs)
{
    return (currentTimeUs > lastTimeUs) ? (currentTimeUs - lastTimeUs) : 0;
}
