/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "timerStm32f4.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "boreasHalMcu/CMSIS/Driver_Common.h"
#include "boreasHalMcu/utils.h"
#include "mcuPeripheralDef.h"
#include "stm32f4xx_hal_rcc.h"

#define DIVIDER_MICROSECONDS (1000000)

typedef struct
{
    TIM_TypeDef* instance;
    IRQn_Type isr;
} TimerIsr;

static TimerIsr timerIsrMap[] = {
    {TIM2, TIM2_IRQn},
    {TIM3, TIM3_IRQn},
    {TIM4, TIM4_IRQn},
    {TIM5, TIM5_IRQn},
};

typedef struct
{
    TIM_HandleTypeDef handle;
    TIM_MasterConfigTypeDef masterConfigTypeDef;
    TimerElapsedCb cb;
    void* cbCtx;
    bool isInitiated;
} Context;

static Context context[NBR_OF_TIMER];

static void timerHalPeriodElapsedCb(TIM_HandleTypeDef* htim);

static Context* getNewContext()
{
    Context* ctx = NULL;

    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(context); index++)
    {
        if (context[index].isInitiated == false)
        {
            context[index].isInitiated = true;
            ctx = &context[index];
            ctx->cb = NULL;
            ctx->cbCtx = NULL;
            break;
        }
    }

    return ctx;
}

static bool initPortClock(const TIM_TypeDef* const timerHal)
{
    // There is no TIM1
    if (timerHal == TIM2)
    {
        __HAL_RCC_TIM2_CLK_ENABLE();
        return true;
    }

    if (timerHal == TIM3)
    {
        __HAL_RCC_TIM3_CLK_ENABLE();
        return true;
    }

    if (timerHal == TIM4)
    {
        __HAL_RCC_TIM4_CLK_ENABLE();
        return true;
    }

    if (timerHal == TIM5)
    {
        __HAL_RCC_TIM5_CLK_ENABLE();
        return true;
    }

    return false;
}

static Context* retrieveContext(TIM_TypeDef* instance)
{
    Context* ctx = NULL;
    for (uint32_t i = 0; i < DATA_ARRAY_LENGTH(context); i++)
    {
        if (context[i].handle.Instance == instance)
        {
            ctx = &context[i];
        }
    }
    return ctx;
}

static IRQn_Type getInterrupt(const TIM_TypeDef* instance)
{
    IRQn_Type isr = TIM2_IRQn;

    for (uint32_t i = 0; i < DATA_ARRAY_LENGTH(timerIsrMap); i++)
    {
        if (instance == timerIsrMap[i].instance)
        {
            isr = timerIsrMap[i].isr;
        }
    }
    return isr;
}

static bool timerHalComputeParameters(uint32_t targetPeriod, uint32_t* prescaler, uint32_t* preload)
{
    bool res = false;
    uint32_t sysClk = HAL_RCC_GetHCLKFreq();
    uint64_t period64bit = targetPeriod;

    if (prescaler != NULL && preload != NULL)
    {
        for (uint32_t psc = 0; psc <= UINT16_MAX; psc++)
        {
            // Period = Prescaler * Preload / FCLK
            double pld = (double)(period64bit * (sysClk / DIVIDER_MICROSECONDS)) / (double)(psc + 1);
            uint32_t pldInteger = (uint32_t)(pld + 0.5f);

            // Check if calculation result gave an exact multiplier
            if (pldInteger <= UINT16_MAX && period64bit * (sysClk / DIVIDER_MICROSECONDS) == (psc + 1) * pldInteger)
            {
                *prescaler = psc;
                *preload = pldInteger;
                res = true;
                break;
            }
        }
    }
    return res;
}

TIM_HandleTypeDef* timerHalInit(TIM_TypeDef* instance)
{
    TIM_HandleTypeDef* htim = NULL;
    Context* ctx = getNewContext();

    assert(ctx != NULL);

    if (ctx != NULL && instance != NULL)
    {
        if (!initPortClock(instance))
        {
            memset(ctx, 0, sizeof(*ctx));
            return NULL;
        }

        htim = &ctx->handle;
        ctx->handle.Instance = instance;
        ctx->handle.Init.Prescaler = 0;
        ctx->handle.Init.Period = 0;
        ctx->handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
        ctx->handle.Init.CounterMode = TIM_COUNTERMODE_UP;
        ctx->handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
        ctx->handle.Channel = TIM_CHANNEL_1;
        HAL_TIM_Base_Init(&ctx->handle);

        ctx->masterConfigTypeDef.MasterOutputTrigger = TIM_CR2_MMS_0;
        ctx->masterConfigTypeDef.MasterSlaveMode = TIM_MASTERSLAVEMODE_ENABLE;
        HAL_TIMEx_MasterConfigSynchronization(&ctx->handle, &ctx->masterConfigTypeDef);

        IRQn_Type isrType = getInterrupt(ctx->handle.Instance);
        __HAL_TIM_ENABLE_IT(&ctx->handle, TIM_DIER_UIE);
        HAL_NVIC_SetPriority(isrType, 7, 0);
        HAL_NVIC_ClearPendingIRQ(isrType);
        HAL_NVIC_EnableIRQ(isrType);
    }
    return htim;
}

int32_t timerHalStart(TIM_HandleTypeDef* htim, TimerElapsedCb cb, void* cbContext)
{
    int32_t res = ARM_DRIVER_ERROR;
    Context* ctx = container_of(htim, Context, handle);

    if (ctx != NULL)
    {
        if (cb != NULL)
        {
            ctx->cb = cb;
        }

        if (cbContext != NULL)
        {
            ctx->cbCtx = cbContext;
        }

        res = HAL_TIM_Base_Start_IT(&ctx->handle) == HAL_OK ? ARM_DRIVER_OK : ARM_DRIVER_ERROR;
    }
    return res;
}

int32_t timerHalStop(TIM_HandleTypeDef* htim)
{
    int32_t res = ARM_DRIVER_ERROR;
    Context* ctx = container_of(htim, Context, handle);

    if (ctx != NULL)
    {
        res = HAL_TIM_Base_Stop_IT(&ctx->handle) == HAL_OK ? ARM_DRIVER_OK : ARM_DRIVER_ERROR;
    }
    return res;
}

int32_t timerHalSetPeriod(TIM_HandleTypeDef* htim, uint32_t periodUs)
{
    int32_t res = ARM_DRIVER_ERROR;
    Context* ctx = container_of(htim, Context, handle);
    uint32_t prescaler = 0;
    uint32_t preload = 0;

    if (ctx != NULL)
    {
        res = timerHalComputeParameters(periodUs, &prescaler, &preload) ? ARM_DRIVER_OK : ARM_DRIVER_ERROR;
        ctx->handle.Init.Prescaler = prescaler;
        ctx->handle.Init.Period = preload;
        if (res == ARM_DRIVER_OK)
        {
            res = HAL_TIM_Base_Init(&ctx->handle) == HAL_OK ? ARM_DRIVER_OK : ARM_DRIVER_ERROR;
        }

        if (res == ARM_DRIVER_OK)
        {
            res =
                HAL_TIM_RegisterCallback(&ctx->handle, HAL_TIM_PERIOD_ELAPSED_CB_ID, timerHalPeriodElapsedCb) == HAL_OK
                    ? ARM_DRIVER_OK
                    : ARM_DRIVER_ERROR;
        }
    }
    return res;
}

static void timerHalPeriodElapsedCb(TIM_HandleTypeDef* htim)
{
    Context* ctx = container_of(htim, Context, handle);

    if (ctx != NULL)
    {
        if (ctx->cb != NULL)
        {
            ctx->cb(ctx->cbCtx);
        }
    }
}

void TIM2_IRQHandler(void)
{
    Context* ctx = retrieveContext(TIM2);
    if (ctx != NULL)
    {
        HAL_TIM_IRQHandler(&ctx->handle);
    }
}

void TIM3_IRQHandler(void)
{
    Context* ctx = retrieveContext(TIM3);
    if (ctx != NULL)
    {
        HAL_TIM_IRQHandler(&ctx->handle);
    }
}

void TIM4_IRQHandler(void)
{
    Context* ctx = retrieveContext(TIM4);
    if (ctx != NULL)
    {
        HAL_TIM_IRQHandler(&ctx->handle);
    }
}

void TIM5_IRQHandler(void)
{
    Context* ctx = retrieveContext(TIM5);
    if (ctx != NULL)
    {
        HAL_TIM_IRQHandler(&ctx->handle);
    }
}

UNIT_TEST_FUNCTION(void timerHalCleanUp(void) { memset(context, 0, sizeof(context)); })
