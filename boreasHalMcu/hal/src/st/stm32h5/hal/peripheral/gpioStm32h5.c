/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>
#include <gpioStm32h5.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasUtils/data.h"
#include "mcuPeripheralDef.h"

typedef struct
{
    uint8_t irqNumber;
    GpioIsrCb isrCallback;
    void* isrCallbackCtx;
    GpioIsr type;
} GpioIsrCtx;

typedef struct
{
    bool isInitiated;
    const Stm32H5GpioHal* hal;
    Gpio driver;
    GpioIsrCtx isr;
    uint32_t initialMode;
    uint32_t currentMode;
} Context;

static const Gpio gpioDriverDef;

static bool isInitialized = false;
static Context contextArray[NBR_OF_GPIO];

/*
 * Private Section
 */

static void initialized(void);
static void initiateDriver(Context* ctx);
static bool isAnOutput(uint32_t mode);
static bool isValidPtr(uintptr_t ptr);

GpioState gpioHalGet(const Gpio* gpio);
bool gpioHalSet(const Gpio* gpio, GpioState newState);
bool gpioHalRegisterISR(const Gpio* gpio, GpioIsr isrMode, GpioIsrCb cb, void* cbCtx);
bool gpioHalUnregisterISR(const Gpio* gpio);

/*
 * Private Section
 */
static void initialized(void)
{
    memset(contextArray, 0, sizeof(contextArray));
    isInitialized = true;
}

static bool isAnOutput(uint32_t mode)
{
    return (mode == GPIO_MODE_OUTPUT_OD || mode == GPIO_MODE_OUTPUT_PP);
}

static bool isValidPtr(uintptr_t ptr)
{
    return ((ptr >= ((uintptr_t)contextArray)) && (ptr < (((uintptr_t)contextArray) + sizeof(contextArray))));
}

static Context* getNewContext()
{
    Context* ctx = NULL;

    for (int index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isInitiated == false)
        {
            contextArray[index].isInitiated = true;
            ctx = &contextArray[index];
            break;
        }
    }

    return ctx;
}

static bool isHalAlreadyInitialized(const Stm32H5GpioHal* hal)
{
    bool res = false;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isInitiated == true && contextArray[index].hal == hal)
        {
            res = true;
            break;
        }
    }
    return res;
}

static void initiateDriver(Context* ctx)
{
    memcpy(&ctx->driver, &gpioDriverDef, sizeof(gpioDriverDef));
}

static bool isInterruptible(uint32_t mode)
{
    return (mode == GPIO_MODE_IT_RISING_FALLING || mode == GPIO_MODE_IT_FALLING || mode == GPIO_MODE_IT_RISING);
}

static bool isIsrNumberUsed(uint8_t isrNumber)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context* currCtx = &contextArray[index];

        if (currCtx->isInitiated && isInterruptible(currCtx->currentMode) && currCtx->isr.irqNumber == isrNumber)
        {
            return true;
        }
    }
    return false;
}

static bool isExtiAlreadyUsed(GPIO_TypeDef* ioPort, uint32_t pin)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context* currCtx = &contextArray[index];

        if (currCtx->isInitiated && isInterruptible(currCtx->currentMode) && currCtx->hal->ioDef.Pin == pin &&
            currCtx->hal->ioPort != ioPort)
        {
            return true;
        }
    }
    return false;
}

static uint8_t getIrqNumber(uint32_t pin)
{
    uint8_t irqNumber;

    switch (pin)
    {
        case GPIO_PIN_0:
            irqNumber = EXTI0_IRQn;
            break;

        case GPIO_PIN_1:
            irqNumber = EXTI1_IRQn;
            break;

        case GPIO_PIN_2:
            irqNumber = EXTI2_IRQn;
            break;

        case GPIO_PIN_3:
            irqNumber = EXTI3_IRQn;
            break;

        case GPIO_PIN_4:
            irqNumber = EXTI4_IRQn;
            break;

        case GPIO_PIN_5:
            irqNumber = EXTI5_IRQn;
            break;

        case GPIO_PIN_6:
            irqNumber = EXTI6_IRQn;
            break;

        case GPIO_PIN_7:
            irqNumber = EXTI7_IRQn;
            break;

        case GPIO_PIN_8:
            irqNumber = EXTI8_IRQn;
            break;

        case GPIO_PIN_9:
            irqNumber = EXTI9_IRQn;
            break;

        case GPIO_PIN_10:
            irqNumber = EXTI10_IRQn;
            break;

        case GPIO_PIN_11:
            irqNumber = EXTI11_IRQn;
            break;

        case GPIO_PIN_12:
            irqNumber = EXTI12_IRQn;
            break;

        case GPIO_PIN_13:
            irqNumber = EXTI13_IRQn;
            break;

        case GPIO_PIN_14:
            irqNumber = EXTI14_IRQn;
            break;

        case GPIO_PIN_15:
            irqNumber = EXTI15_IRQn;
            break;

        default:
            irqNumber = 0;
            break;
    }
    return irqNumber;
}

static bool stm32h5GpioInitPortClock(const GPIO_TypeDef* ioPort)
{
    if (ioPort == GPIOA)
    {
        __HAL_RCC_GPIOA_CLK_ENABLE();
    }
    else if (ioPort == GPIOB)
    {
        __HAL_RCC_GPIOB_CLK_ENABLE();
    }
    else if (ioPort == GPIOC)
    {
        __HAL_RCC_GPIOC_CLK_ENABLE();
    }
    else if (ioPort == GPIOD)
    {
        __HAL_RCC_GPIOD_CLK_ENABLE();
    }
    else if (ioPort == GPIOE)
    {
        __HAL_RCC_GPIOE_CLK_ENABLE();
    }
    else if (ioPort == GPIOF)
    {
        __HAL_RCC_GPIOF_CLK_ENABLE();
    }
    else if (ioPort == GPIOG)
    {
        __HAL_RCC_GPIOG_CLK_ENABLE();
    }
    else if (ioPort == GPIOH)
    {
        __HAL_RCC_GPIOH_CLK_ENABLE();
    }
    else if (ioPort == GPIOI)
    {
        __HAL_RCC_GPIOI_CLK_ENABLE();
    }
    else
    {
        return false;
    }
    return true;
}

/*
 * Public Section
 */

bool stm32h5GpioHalInitRaw(const Stm32H5GpioHal* gpioHal)
{
    bool res = gpioHal != NULL;
    res = res && stm32h5GpioInitPortClock(gpioHal->ioPort);
    if (res)
    {
        if (isAnOutput(gpioHal->ioDef.Mode))
        {
            HAL_GPIO_WritePin(gpioHal->ioPort, gpioHal->ioDef.Pin, gpioHal->initState);
        }
        HAL_GPIO_Init(gpioHal->ioPort, (GPIO_InitTypeDef*)&gpioHal->ioDef);
    }
    assert(res);
    return res;
}

const Gpio* stm32h5GpioHalInit(const Stm32H5GpioHal* gpioHal)
{
    assert(gpioHal != NULL);
    assert(!isHalAlreadyInitialized(gpioHal));

    if (gpioHal == NULL || isHalAlreadyInitialized(gpioHal))
    {
        return NULL;
    }

    if (!isInitialized)
    {
        initialized();
    }

    Context* ctx = stm32h5GpioHalInitRaw(gpioHal) ? getNewContext() : NULL;

    assert(ctx != NULL);

    if (ctx == NULL)
    {
        return NULL;
    }

    ctx->hal = gpioHal;
    ctx->initialMode = gpioHal->ioDef.Mode;
    ctx->currentMode = gpioHal->ioDef.Mode;
    ctx->isInitiated = true;

    initiateDriver(ctx);

    return &ctx->driver;
}

bool stm32h5GpioHalUnInit(const Gpio* gpio)
{
    assert(gpio != NULL);
    assert(isValidPtr((uintptr_t)gpio));

    if (gpio == NULL || !isValidPtr((uintptr_t)gpio))
    {
        return false;
    }

    Context* ctx = container_of(gpio, Context, driver);

    HAL_NVIC_DisableIRQ(ctx->isr.irqNumber);
    HAL_NVIC_ClearPendingIRQ(ctx->isr.irqNumber);
    HAL_GPIO_DeInit(ctx->hal->ioPort, ctx->hal->ioDef.Pin);

    // Reset isInitiazed field by resetting the entire structure.
    memset(ctx, 0, sizeof(Context));

    return true;
}

const Gpio* halGpioInit(const Stm32H5GpioHal* const gpioHal)
{
    return stm32h5GpioHalInit(gpioHal);
}

bool halGpioUnInit(const Gpio* const gpio)
{
    return stm32h5GpioHalUnInit(gpio);
}

bool gpioHalRegisterISR(const Gpio* gpio, GpioIsr isrMode, GpioIsrCb cb, void* cbCtx)
{
    assert(gpio != NULL);
    assert(isValidPtr((uintptr_t)gpio));
    assert(isrMode != GPIO_ISR_NONE);
    assert(cb != NULL);

    if (gpio == NULL || !isValidPtr((uintptr_t)gpio) || isrMode == GPIO_ISR_NONE || cb == NULL)
    {
        return false;
    }

    Context* ctx = container_of(gpio, Context, driver);

    assert(!isExtiAlreadyUsed(ctx->hal->ioPort, ctx->hal->ioDef.Pin));
    if (isExtiAlreadyUsed(ctx->hal->ioPort, ctx->hal->ioDef.Pin))
    {
        return false;
    }

    uint32_t mode = 0;
    switch (isrMode)
    {
        case GPIO_ISR_BOTH:
            mode = GPIO_MODE_IT_RISING_FALLING;
            break;
        case GPIO_ISR_FALLING:
            mode = GPIO_MODE_IT_FALLING;
            break;
        case GPIO_ISR_RISING:
            mode = GPIO_MODE_IT_RISING;
            break;
        default:
            return false;
    }

    ctx->isr.irqNumber = getIrqNumber(ctx->hal->ioDef.Pin);
    assert(ctx->isr.irqNumber != 0);
    if (ctx->isr.irqNumber == 0)
    {
        return false;
    }

    ctx->currentMode = mode;

    GPIO_InitTypeDef ioDef = ctx->hal->ioDef;
    ioDef.Mode = ctx->currentMode;

    HAL_NVIC_DisableIRQ(ctx->isr.irqNumber);
    HAL_GPIO_Init(ctx->hal->ioPort, &ioDef);

    ctx->isr.type = isrMode;
    ctx->isr.isrCallback = cb;
    ctx->isr.isrCallbackCtx = cbCtx;

    HAL_NVIC_SetPriority(ctx->isr.irqNumber, ctx->hal->ioIsr.irqPriority, ctx->hal->ioIsr.irqSubPriority);
    HAL_NVIC_ClearPendingIRQ(ctx->isr.irqNumber);
    HAL_NVIC_EnableIRQ(ctx->isr.irqNumber);

    return true;
}

bool gpioHalUnregisterISR(const Gpio* gpio)
{
    assert(gpio != NULL);
    assert(isValidPtr((uintptr_t)gpio));

    if (gpio == NULL || !isValidPtr((uintptr_t)gpio))
    {
        return false;
    }

    Context* ctx = container_of(gpio, Context, driver);

    HAL_NVIC_DisableIRQ(ctx->isr.irqNumber);

    ctx->currentMode = GPIO_MODE_INPUT;

    GPIO_InitTypeDef ioDef = ctx->hal->ioDef;
    ioDef.Mode = ctx->currentMode;

    ctx->isr.type = GPIO_ISR_NONE;
    ctx->isr.isrCallback = NULL;
    ctx->isr.isrCallbackCtx = NULL;

    HAL_GPIO_Init(ctx->hal->ioPort, &ioDef);

    if (isIsrNumberUsed(ctx->isr.irqNumber))
    {
        HAL_NVIC_EnableIRQ(ctx->isr.irqNumber);
    }

    return true;
}

static bool configureAsInput(Context* ctx)
{
    const uint32_t currentMode = ctx->currentMode;

    if (currentMode == GPIO_MODE_INPUT || currentMode == GPIO_MODE_IT_RISING || currentMode == GPIO_MODE_IT_FALLING ||
        currentMode == GPIO_MODE_IT_RISING_FALLING || currentMode == GPIO_MODE_EVT_RISING ||
        currentMode == GPIO_MODE_EVT_FALLING || currentMode == GPIO_MODE_EVT_RISING_FALLING)
    {
        return true;
    }

    ctx->currentMode = GPIO_MODE_INPUT;

    GPIO_InitTypeDef ioDef = ctx->hal->ioDef;
    ioDef.Mode = ctx->currentMode;

    HAL_GPIO_Init(ctx->hal->ioPort, &ioDef);

    return true;
}

static bool configureAsOutput(Context* ctx)
{
    const uint32_t currentMode = ctx->currentMode;

    if (currentMode == GPIO_MODE_OUTPUT_PP || currentMode == GPIO_MODE_OUTPUT_OD)
    {
        return true;
    }

    if (ctx->initialMode != GPIO_MODE_OUTPUT_PP && ctx->initialMode != GPIO_MODE_OUTPUT_OD)
    {
        return false;
    }

    ctx->currentMode = ctx->initialMode;

    GPIO_InitTypeDef ioDef = ctx->hal->ioDef;
    ioDef.Mode = ctx->currentMode;

    HAL_GPIO_Init(ctx->hal->ioPort, &ioDef);

    return true;
}

static bool gpioHalSetDirection(const Gpio* gpio, GpioDirection direction)
{
    assert(gpio != NULL);
    assert(isValidPtr((uintptr_t)gpio));

    Context* ctx = container_of(gpio, Context, driver);

    if (ctx->hal->ioDef.Mode == GPIO_MODE_AF_OD || ctx->hal->ioDef.Mode == GPIO_MODE_AF_PP)
    {
        return false;
    }

    bool res = false;

    if (direction == GPIO_DIRECTION_INPUT)
    {
        res = configureAsInput(ctx);
    }
    else
    {
        res = configureAsOutput(ctx);
    }

    return res;
}


bool gpioHalSet(const Gpio* gpio, GpioState newState)
{
    bool res = false;
    assert(gpio != NULL);
    assert(newState != GPIO_STATE_INVALID);
    assert(isValidPtr((uintptr_t)gpio));

    Context* ctx = container_of(gpio, Context, driver);

    bool ioIsAnOutput = isAnOutput(ctx->currentMode);
    assert(ioIsAnOutput);

    // If assert are removed on release binary, ensure we don't set an input.
    if (ioIsAnOutput)
    {
        HAL_GPIO_WritePin(ctx->hal->ioPort, ctx->hal->ioDef.Pin,
                          newState == GPIO_STATE_HIGH ? GPIO_PIN_SET : GPIO_PIN_RESET);
        res = true;
    }

    return res;
}

GpioState gpioHalGet(const Gpio* gpio)
{
    assert(gpio != NULL);
    assert(isValidPtr((uintptr_t)gpio));

    Context* ctx = container_of(gpio, Context, driver);

    GPIO_PinState readState = HAL_GPIO_ReadPin(ctx->hal->ioPort, ctx->hal->ioDef.Pin);

    return (readState == GPIO_PIN_RESET ? GPIO_STATE_LOW : GPIO_STATE_HIGH);
}

/**
 *
 * @param GPIO_Pin
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context ctx = contextArray[index];

        if (ctx.isInitiated && ctx.hal->ioDef.Pin == GPIO_Pin && ctx.isr.type != GPIO_ISR_NONE &&
            isInterruptible(ctx.currentMode))
        {
            // STM32h5 don't provide any register to determine if the event occurred on
            // a rising or a falling edge. This driver will do a best effort to determine
            // the state transition based on the current IO state after IRQ.
            GPIO_PinState state = HAL_GPIO_ReadPin(ctx.hal->ioPort, ctx.hal->ioDef.Pin);

            GpioIsr transition = (state == GPIO_PIN_SET ? GPIO_ISR_RISING : GPIO_ISR_FALLING);

            ctx.isr.isrCallback(&contextArray[index].driver, ctx.isr.isrCallbackCtx, transition);
        }
    }
}

/**
 * @brief This function handles GPIOs interrupt.
 */
void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

void EXTI1_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
}

void EXTI2_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_2);
}

void EXTI3_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_3);
}

void EXTI4_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_4);
}

void EXTI5_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_5);
}

void EXTI6_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_6);
}

void EXTI7_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
}

void EXTI8_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_8);
}

void EXTI9_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_9);
}

void EXTI10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_10);
}

void EXTI11_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_11);
}

void EXTI12_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_12);
}

void EXTI13_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13);
}

void EXTI14_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_14);
}

void EXTI15_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_15);
}

void handleIsr(uint16_t GPIO_Pin, GpioIsr transition)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context ctx = contextArray[index];

        if (ctx.isInitiated && ctx.hal->ioDef.Pin == GPIO_Pin && ctx.isr.type != GPIO_ISR_NONE &&
            isInterruptible(ctx.currentMode))
        {
            ctx.isr.isrCallback(&contextArray[index].driver, ctx.isr.isrCallbackCtx, transition);
        }
    }
}

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
    handleIsr(GPIO_Pin, GPIO_ISR_RISING);
}

void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
    handleIsr(GPIO_Pin, GPIO_ISR_FALLING);
}

static const Gpio gpioDriverDef = {gpioHalSetDirection, gpioHalSet, gpioHalGet, gpioHalRegisterISR,
                                   gpioHalUnregisterISR};

UNIT_TEST_FUNCTION(void gpioHalCleanUp(void) { memset(contextArray, 0, sizeof(contextArray)); })
