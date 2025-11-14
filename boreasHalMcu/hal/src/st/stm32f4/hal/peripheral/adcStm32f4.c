/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#include "adcStm32f4.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "boreasHalMcu/CMSIS/Driver_Common.h"
#include "boreasHalMcu/drivers/adc/adc.h"
#include "boreasHalMcu/utils.h"
#include "mcuPeripheralDef.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f4xx_hal_rcc.h"
#include "timerStm32f4.h"

typedef struct
{
    GPIO_TypeDef* ioPort;
    uint32_t pinNumber;
} AdcPin;

/* Mapping of ADC channel# to STM32F4xx port/pin */
static const AdcPin adcChannelConfigs[MAX_NBR_OF_ADC_CHANNELS] = {
    {GPIOC, GPIO_PIN_0}, // ADC1 IN1 / ADC4 IN1
    {GPIOC, GPIO_PIN_1}, // ADC1 IN2 / ADC4 IN2
    {GPIOC, GPIO_PIN_2}, // ADC1 IN3 / ADC4 IN3
    {GPIOC, GPIO_PIN_3}, // ADC1 IN4 / ADC4 IN4

    {GPIOA, GPIO_PIN_0}, // ADC1 IN5
    {GPIOA, GPIO_PIN_1}, // ADC1 IN6
    {GPIOA, GPIO_PIN_2}, // ADC1 IN7
    {GPIOA, GPIO_PIN_3}, // ADC1 IN8

    {GPIOA, GPIO_PIN_4}, // ADC1 IN9  / ADC4 IN9
    {GPIOA, GPIO_PIN_5}, // ADC1 IN10 / ADC4 IN10
    {GPIOA, GPIO_PIN_6}, // ADC1 IN11 / ADC4 IN11
    {GPIOA, GPIO_PIN_7}, // ADC1 IN12 / ADC4 IN20

    {GPIOC, GPIO_PIN_4}, // ADC1 IN13 / ADC4 IN22
    {GPIOC, GPIO_PIN_5}, // ADC1 IN14 / ADC4 IN23
    {GPIOB, GPIO_PIN_0}, // ADC1 IN15 / ADC4 IN18
    {GPIOB, GPIO_PIN_1}, // ADC1 IN16 / ADC4 IN19
};

typedef struct
{
    ADC_TypeDef* instance;
    TIM_HandleTypeDef* timerHandle;
    AdcMode mode;
    uint16_t currentConversionRank;
    uint8_t nbrActiveChannels;
    bool isInitiated;
} AdcContext;

typedef struct
{
    AdcContext* adcCtx;
    const Stm32F4AdcHal* hal;
    Adc adcDriver;
    AdcConversionCb cb;
    void* cbCtx;
    bool isInitiated;
} Context;

static Context context[NBR_OF_ADC_CHANNELS];
static AdcContext adcContext[NBR_OF_ADC];

#define CHECK_AND_GET_CONTEXT(adc, errorReturnValue, name)                                                             \
    Context* ctx = container_of(adc, Context, adcDriver);                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        assert((adc != NULL));                                                                                         \
        assert(isValidPtr((uintptr_t)adc));                                                                            \
                                                                                                                       \
        if (adc == NULL || !isValidPtr((uintptr_t)adc))                                                                \
        {                                                                                                              \
            return ARM_DRIVER_ERROR_PARAMETER;                                                                         \
        }                                                                                                              \
                                                                                                                       \
        if (ctx == NULL)                                                                                               \
        {                                                                                                              \
            return ARM_DRIVER_ERROR;                                                                                   \
        }                                                                                                              \
    }                                                                                                                  \
    while (0)


/*
 * Private Section
 */

static int32_t adcHalRead(const Adc* adc, int32_t* value);
static int32_t adcHalSetMode(const Adc* adc, AdcMode mode);
static int32_t adcHalSetPeriod(const Adc* adc, uint32_t periodUs);
static int32_t adcHalRegisterCallback(const Adc* adc, AdcConversionCb cb, void* cbCtx);
static int32_t adcHalUnregisterCallback(const Adc* adc);
static void conversionEndCallback(void* _cb);

static void initiateDriver(Context* ctx)
{
    ctx->adcDriver.read = adcHalRead;
    ctx->adcDriver.setMode = adcHalSetMode;
    ctx->adcDriver.setPeriod = adcHalSetPeriod;
    ctx->adcDriver.registerCallback = adcHalRegisterCallback;
    ctx->adcDriver.unregisterCallback = adcHalUnregisterCallback;
}

static AdcContext* getNewAdcContext()
{
    AdcContext* ctx = NULL;

    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(adcContext); index++)
    {
        if (adcContext[index].isInitiated == false)
        {
            adcContext[index].isInitiated = true;
            ctx = &adcContext[index];
            break;
        }
    }

    return ctx;
}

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
            break;
        }
    }

    return ctx;
}

static bool initPortClock(const Stm32F4AdcHal* const adcHal)
{
    if (adcHal->instance == ADC1)
    {
        __HAL_RCC_ADC1_CLK_ENABLE();
        return true;
    }
#ifdef ADC2
    if (adcHal->instance == ADC2)
    {
        __HAL_RCC_ADC2_CLK_ENABLE();
        return true;
    }
#endif
#ifdef ADC3
    if (adcHal->instance == ADC3)
    {
        __HAL_RCC_ADC3_CLK_ENABLE();
        return true;
    }
#endif

    return false;
}

static AdcContext* getAcdCtx(ADC_TypeDef* instance)
{
    AdcContext* ctx = NULL;

    for (uint32_t i = 0; i < DATA_ARRAY_LENGTH(adcContext); i++)
    {
        if (adcContext[i].instance == instance)
        {
            ctx = &adcContext[i];
            break;
        }
    }
    return ctx;
}

static bool isValidPtr(uintptr_t ptr)
{
    return ((ptr >= ((uintptr_t)context)) && (ptr < (((uintptr_t)context) + sizeof(context))));
}

static bool configureAnalogGpio(uint8_t channel)
{
    if (channel >= MAX_NBR_OF_ADC_CHANNELS)
    {
        return false;
    }

    GPIO_InitTypeDef ioDef = {
        .Pin = adcChannelConfigs[channel].pinNumber,
        .Mode = GPIO_MODE_ANALOG,
        .Pull = GPIO_NOPULL,
    };

    HAL_GPIO_Init(adcChannelConfigs[channel].ioPort, &ioDef);

    return true;
}

static void conversionEndCallback(void* _cb)
{
    AdcContext* ctx = (AdcContext*)_cb;

    assert(ctx != NULL);

    if (ctx != NULL)
    {
        ctx->currentConversionRank = 1;
        ADC_SoftwareStartConv(ctx->instance);
    }
}

static bool adcInit(AdcContext* ctx, const Stm32F4AdcHal* const hal)
{
    if (!initPortClock(hal))
    {
        return false;
    }

    ADC_CommonInitTypeDef adcCommonDef;

    ADC_CommonStructInit(&adcCommonDef);
    ADC_EOCOnEachRegularChannelCmd(hal->instance, ENABLE);

    ADC_CommonInit(&adcCommonDef);
    ADC_Init(hal->instance, hal->configuration);
    ADC_Cmd(hal->instance, ENABLE);

    bool res = true;

    if (hal->timerInstance != NULL)
    {
        TIM_HandleTypeDef* htim = timerHalInit(hal->timerInstance);
        if (htim != NULL)
        {
            ctx->timerHandle = htim;
            res = true;
        }
        else
        {
            res = false;
        }
    }

    ctx->instance = hal->instance;
    ctx->mode = ADC_MODE_POLLING;
    ctx->currentConversionRank = 1;

    return res;
}

static AdcContext* getOrInitAcdCtx(const Stm32F4AdcHal* const hal)
{
    AdcContext* ctx = getAcdCtx(hal->instance);

    // FIXME If hal contains a different ADC configuration than the on into AdcContext what do we do...

    if (ctx == NULL)
    {
        ctx = getNewAdcContext();

        if (ctx != NULL)
        {
            if (!adcInit(ctx, hal))
            {
                memset(ctx, 0, sizeof(*ctx));
                ctx = NULL;
            }
        }
    }

    return ctx;
}

static Adc* adcChannelInit(AdcContext* adcCtx, const Stm32F4AdcHal* const adcHal)
{
    Context* ctx = getNewContext();

    assert(ctx != NULL);

    if (ctx == NULL)
    {
        return NULL;
    }

    if (!configureAnalogGpio(adcHal->channelNumber))
    {
        memset(ctx, 0, sizeof(*ctx));
        return NULL;
    }

    initiateDriver(ctx);

    ctx->hal = adcHal;
    ctx->adcCtx = adcCtx;
    ctx->adcCtx->nbrActiveChannels++;

    ADC_RegularChannelConfig(adcHal->instance, adcHal->channelNumber, adcHal->rank, adcHal->sampleTime);

    return &ctx->adcDriver;
}

static int32_t adcHalRead(const Adc* adc, int32_t* value)
{
    assert(value != NULL);
    if (value == NULL)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    CHECK_AND_GET_CONTEXT(adc, ARM_DRIVER_ERROR_PARAMETER, ctx);

    ADC_TypeDef* instance = ctx->hal->instance;

    // Set the Current ADC to rank 1
    ADC_RegularChannelConfig(instance, ctx->hal->channelNumber, 1, ctx->hal->sampleTime);
    ADC_SoftwareStartConv(instance);

    while (!ADC_GetFlagStatus(instance, ADC_FLAG_EOC))
        ;

    int32_t _adcValue = ADC_GetConversionValue(instance);
    *value = (_adcValue * ctx->hal->maxVoltageValue);
    *value *= 10;
    *value /= ctx->hal->maxBinaryValue;
    *value += 5;
    *value /= 10;

    return ARM_DRIVER_OK;
}

static int32_t configureAutoMode(Context* ctx)
{
    if (ctx->adcCtx->mode == ADC_MODE_AUTOMATIC)
    {
        return ARM_DRIVER_OK;
    }

    if (ctx->adcCtx->timerHandle == NULL)
    {
        return ARM_DRIVER_ERROR;
    }

    ctx->adcCtx->mode = ADC_MODE_AUTOMATIC;
    HAL_NVIC_SetPriority(ADC_IRQn, 7, 0);
    HAL_NVIC_ClearPendingIRQ(ADC_IRQn);
    HAL_NVIC_EnableIRQ(ADC_IRQn);
    ADC_ITConfig(ctx->adcCtx->instance, ADC_IT_EOC, ENABLE);

    return timerHalStart(ctx->adcCtx->timerHandle, conversionEndCallback, ctx->adcCtx);
}

static int32_t configurePollingMode(Context* ctx)
{
    if (ctx->adcCtx->mode == ADC_MODE_POLLING)
    {
        return ARM_DRIVER_OK;
    }

    int32_t status = ARM_DRIVER_OK;

    if (ctx->adcCtx->timerHandle != NULL)
    {
        status = timerHalStop(ctx->adcCtx->timerHandle);
    }

    // FIXME: Right now, polling mode is only supported for 1 channel
    ctx->adcCtx->mode = ADC_MODE_POLLING;
    HAL_NVIC_DisableIRQ(ADC_IRQn);
    ADC_ITConfig(ctx->adcCtx->instance, ADC_IT_EOC, DISABLE);

    return status;
}

static int32_t adcHalSetMode(const Adc* adc, AdcMode mode)
{
    CHECK_AND_GET_CONTEXT(adc, ARM_DRIVER_ERROR_PARAMETER, ctx);

    int32_t status = ARM_DRIVER_ERROR;

    switch (mode)
    {
        case ADC_MODE_AUTOMATIC:
            status = configureAutoMode(ctx);
            break;

        case ADC_MODE_POLLING:
            status = configurePollingMode(ctx);
            break;

        default:
            break;
    }

    return status;
}

static int32_t adcHalSetPeriod(const Adc* adc, uint32_t periodUs)
{
    CHECK_AND_GET_CONTEXT(adc, ARM_DRIVER_ERROR_PARAMETER, ctx);

    // Currently supports one sampling rate shared by all enabled channels. Could be made to support
    // common denominator mode, or multiple timers.
    return timerHalSetPeriod(ctx->adcCtx->timerHandle, periodUs);
}

static int32_t adcHalRegisterCallback(const Adc* adc, AdcConversionCb cb, void* cbCtx)
{
    CHECK_AND_GET_CONTEXT(adc, ARM_DRIVER_ERROR_PARAMETER, ctx);

    ctx->cb = cb;
    ctx->cbCtx = cbCtx;

    return ARM_DRIVER_OK;
}

static int32_t adcHalUnregisterCallback(const Adc* adc)
{
    CHECK_AND_GET_CONTEXT(adc, ARM_DRIVER_ERROR_PARAMETER, ctx);

    ctx->cb = NULL;
    ctx->cbCtx = NULL;

    return ARM_DRIVER_OK;
}

/*
 * Public Section
 */

const Adc* stm32f4AdcHalInit(const Stm32F4AdcHal* const hal)
{
    assert(hal != NULL);

    if (hal == NULL)
    {
        return NULL;
    }

    AdcContext* ctx = getOrInitAcdCtx(hal);

    if (ctx == NULL)
    {
        return NULL;
    }

    return adcChannelInit(ctx, hal);
}

bool stm32f4AdcHalUnInit(const Adc* adc)
{
    (void)adc;

    return false;
}

void ADC_IRQHandler(void)
{
    int32_t adcValue = 0;
    AdcContext* adcCtx = NULL;

#ifdef ADC1
    if (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC))
    {
        adcValue = ADC_GetConversionValue(ADC1);
        adcCtx = getAcdCtx(ADC1);
    }
#endif
#ifdef ADC2
    else if (ADC_GetFlagStatus(ADC2, ADC_FLAG_EOC))
    {
        adcValue = ADC_GetConversionValue(ADC2);
        adcCtx = getAcdCtx(ADC1);
    }
#endif
#ifdef ADC3
    else if (ADC_GetFlagStatus(ADC3, ADC_FLAG_EOC))
    {
        adcValue = ADC_GetConversionValue(ADC3);
        adcCtx = getAcdCtx(ADC1);
    }
#endif
    if (adcCtx != NULL)
    {
        Context* ctx = NULL;

        for (uint32_t i = 0; i < DATA_ARRAY_LENGTH(context); i++)
        {
            if (context[i].adcCtx == adcCtx && context[i].hal->rank == adcCtx->currentConversionRank)
            {
                ctx = &context[i];
                break;
            }
        }

        adcCtx->currentConversionRank++;

        if (adcCtx->currentConversionRank >= adcCtx->nbrActiveChannels)
        {
            adcCtx->currentConversionRank = 1;
        }

        if (ctx != NULL && ctx->cb != NULL)
        {
            // FIXME Callback call in an ISR
            ctx->cb((adcValue * ctx->hal->maxVoltageValue) / ctx->hal->maxBinaryValue, ctx->cbCtx);
        }
    }

    HAL_NVIC_ClearPendingIRQ(ADC_IRQn);
}

UNIT_TEST_FUNCTION(void stm32f4AdcHalCleanUp(void) {
    memset(adcContext, 0, sizeof(adcContext));
    memset(context, 0, sizeof(context));
    timerHalCleanUp();
})
