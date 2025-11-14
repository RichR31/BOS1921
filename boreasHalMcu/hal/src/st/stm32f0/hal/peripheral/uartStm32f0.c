/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "uartStm32f0.h"

#include <assert.h>
#include <string.h>

#include "boreasHalMcu/CMSIS/Driver_Common.h"
#include "boreasHalMcu/drivers/uart/uart.h"
#include "boreasHalMcu/hal/halMcu.h"
#include "boreasUtils/circularBuffer.h"
#include "boreasUtils/data.h"
#include "boreasUtils/mathUtils.h"
#include "boreasUtils/unitTest.h"
#include "mcuPeripheralDef.h"
#include "stdbool.h"
#include "stm32f0xx_hal_uart.h"


typedef struct
{
    bool isAllocated;

    const Stm32F0UartHal* hal;
    Uart driver;
    UART_HandleTypeDef handle;

    uint8_t rxByte;
    uint32_t rxBuffer[100];
    CircularBuffer cBuf;
} Context;

static const Uart uartDriverDef;

static bool isInitialized = false;
static Context contextArray[NBR_OF_UART];

/*
 * Private Section
 */

static bool isValidPtr(uintptr_t ptr);

static void initializeCtx(void);

static void initDriverFct(Uart* driver);
static bool initPortClock(const Stm32F0UartHal* uartHal);
static Context* getContextFromHal(const Stm32F0UartHal* uartHal);
static Context* acquireContext(const Stm32F0UartHal* uartHal);

static bool isValidPtr(uintptr_t ptr)
{
    return ((ptr >= ((uintptr_t)contextArray)) && (ptr < (((uintptr_t)contextArray) + sizeof(contextArray))));
}

static void initializeCtx(void)
{
    memset(contextArray, 0, sizeof(contextArray));
    isInitialized = true;
}

static void initDriverFct(Uart* driver)
{
    memcpy(driver, &uartDriverDef, sizeof(uartDriverDef));
}

static bool initPortClock(const Stm32F0UartHal* uartHal)
{

    if (uartHal->instance == USART1)
    {
        __HAL_RCC_USART1_CLK_ENABLE();
        HAL_NVIC_SetPriority(USART1_IRQn, 3, 0);
        HAL_NVIC_EnableIRQ(USART1_IRQn);
    }
    else if (uartHal->instance == USART2)
    {
        __HAL_RCC_USART2_CLK_ENABLE();
        HAL_NVIC_SetPriority(USART2_IRQn, 3, 0);
        HAL_NVIC_EnableIRQ(USART2_IRQn);
    }
    else
    {
        return false;
    }

    return true;
}

static bool deInitPortClock(const Stm32F0UartHal* uartHal)
{

    if (uartHal->instance == USART1)
    {
        __HAL_RCC_USART1_CLK_DISABLE();
        HAL_NVIC_DisableIRQ(USART1_IRQn);
    }
    else if (uartHal->instance == USART2)
    {
        __HAL_RCC_USART2_CLK_DISABLE();

        HAL_NVIC_DisableIRQ(USART2_IRQn);
    }
    else
    {
        return false;
    }

    return true;
}

static int32_t convertToArmReturnCode(HAL_StatusTypeDef status)
{
    int32_t res = ARM_DRIVER_ERROR;

    switch (status)
    {
        case HAL_OK:
            res = ARM_DRIVER_OK;
            break;
        case HAL_ERROR:
            res = ARM_DRIVER_ERROR;
            break;
        case HAL_BUSY:
            res = ARM_DRIVER_ERROR_BUSY;
            break;
        case HAL_TIMEOUT:
            res = ARM_DRIVER_ERROR_TIMEOUT;
            break;
    }
    return res;
}

static Context* acquireContext(const Stm32F0UartHal* uartHal)
{
    if (uartHal->instance != USART1 && uartHal->instance != USART2)
    {
        return NULL;
    }

    Context* ctx = getContextFromHal(uartHal);

    for (uint8_t index = 0; ctx == NULL && index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context* currentCtx = &contextArray[index];

        if (currentCtx->isAllocated == false)
        {
            currentCtx->hal = uartHal;
            initDriverFct(&currentCtx->driver);
            currentCtx->isAllocated = true;

            currentCtx->cBuf = CircularBufferCreate((uint8_t*)currentCtx->rxBuffer, sizeof(currentCtx->rxBuffer));

            currentCtx->handle.Instance = (USART_TypeDef*)uartHal->instance;
            currentCtx->handle.Init = uartHal->configuration;
            currentCtx->handle.AdvancedInit = uartHal->advConfiguration;

            if (!initPortClock(uartHal))
            {
                break;
            }

            HAL_StatusTypeDef status = HAL_UART_Init(&currentCtx->handle);

            if (status == HAL_OK)
            {
                ctx = currentCtx;
            }
            else
            {
                memset(currentCtx, 0, sizeof(*currentCtx));
            }
        }
    }

    return ctx;
}

static Context* getContextFromHal(const Stm32F0UartHal* uartHal)
{
    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].hal == uartHal)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}

/*
 * Public Section
 */


const Uart* stm32f0UartHalInit(const Stm32F0UartHal* uartHal)
{
    assert(uartHal != NULL);

    if (uartHal == NULL)
    {
        return false;
    }

    if (!isInitialized)
    {
        initializeCtx();
    }

    bool res = stm32f0GpioHalInitRaw(&uartHal->rx) && stm32f0GpioHalInitRaw(&uartHal->tx);
    Context* ctx = res ? acquireContext(uartHal) : NULL;

    assert(ctx != NULL);

    if (ctx == NULL)
    {
        return false;
    }

    return &ctx->driver;
}

bool stm32f0UartHalUnInit(const Uart* uart)
{
    assert(uart != NULL);
    assert(isValidPtr((uintptr_t)uart));

    if (isValidPtr((uintptr_t)uart) == false)
    {
        return false;
    }

    Context* ctx = container_of(uart, Context, driver);

    deInitPortClock(ctx->hal);

    HAL_UART_AbortReceive_IT(&ctx->handle);
    HAL_UART_DeInit(&ctx->handle);

    memset(ctx, 0, sizeof(*ctx));

    return true;
}

int32_t uartHalEnable(const Uart* uart)
{
    assert(uart != NULL);
    assert(isValidPtr((uintptr_t)uart));

    if (uart == NULL || isValidPtr((uintptr_t)uart) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    Context* ctx = container_of(uart, Context, driver);

    HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);

    return ARM_DRIVER_OK;
}

int32_t uartHalDisable(const Uart* uart)
{
    assert(uart != NULL);
    assert(isValidPtr((uintptr_t)uart));

    if (uart == NULL || isValidPtr((uintptr_t)uart) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    Context* ctx = container_of(uart, Context, driver);

    HAL_UART_AbortReceive_IT(&ctx->handle);

    return ARM_DRIVER_OK;
}

int32_t uartHalRead(const Uart* uart, void* data, size_t dataSize)
{
    assert_param(uart != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)uart));

    if (uart == NULL || data == NULL || isValidPtr((uintptr_t)uart) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(uart, Context, driver);

    HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);

    if (CircularBufferGetDataSize(ctx->cBuf) == 0)
    {
        return ARM_DRIVER_OK;
    }

    task_enter_critical();

    int32_t copyLength = MIN(dataSize, CircularBufferGetDataSize(ctx->cBuf));
    CircularBufferDequeue(ctx->cBuf, copyLength, data);

    task_exit_critical();

    return copyLength;
}

int32_t uartHalSend(const Uart* uart, const void* data, size_t dataSize)
{
    assert_param(uart != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)uart));

    if (uart == NULL || data == NULL || isValidPtr((uintptr_t)uart) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(uart, Context, driver);

    HAL_StatusTypeDef result = HAL_UART_Transmit(&ctx->handle, (void*)data, dataSize, 1000);

    return convertToArmReturnCode(result);
}

__weak void uartHalIrq(const Uart* uart)
{
    (void)uart;
}

/*
 * Private Section
 */

static const Uart uartDriverDef = {
    uartHalEnable, uartHalDisable, NULL, uartHalRead, uartHalSend,
};

static Context* findContext(USART_TypeDef* instance)
{
    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].handle.Instance == instance)
        {
            return &contextArray[index];
        }
    }

    return NULL;
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef* huart)
{
    Context* ctx = findContext(huart->Instance);

    if (ctx == NULL)
    {
        return;
    }

    huart->ErrorCode = HAL_UART_ERROR_NONE;
    HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
{
    Context* ctx = findContext(huart->Instance);

    if (ctx == NULL)
    {
        return;
    }

    if (CircularBufferGetAvailableSpace(ctx->cBuf) > 0)
    {
        CircularBufferEnqueue(ctx->cBuf, &ctx->rxByte, 1);
    }

    HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);
}

#if NBR_OF_UART > 0

static Context* getContextFromInstance(const USART_TypeDef* instance)
{
    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].hal->instance == instance)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}

void USART1_IRQHandler(void)
{
    Context* ctx = getContextFromInstance(USART1);

    if (ctx == NULL)
    {
        return;
    }

    HAL_UART_IRQHandler(&ctx->handle);
    uartHalIrq(&ctx->driver);
}

void USART2_IRQHandler(void)
{
    Context* ctx = getContextFromInstance(USART2);

    if (ctx == NULL)
    {
        return;
    }

    HAL_UART_IRQHandler(&ctx->handle);
    uartHalIrq(&ctx->driver);
}

#endif

const Uart* halUartInit(const Stm32F0UartHal* uartHal)
{
    return stm32f0UartHalInit(uartHal);
}

bool halUartUnInit(const Uart* uart)
{
    return stm32f0UartHalUnInit(uart);
}

void* halUartGetHandle(const Uart* uart)
{
    assert_param(uart != NULL);
    assert_param(isValidPtr((uintptr_t)uart));

    if (uart == NULL || isValidPtr((uintptr_t)uart) == false)
    {
        return NULL;
    }

    Context* ctx = container_of(uart, Context, driver);

    return &ctx->handle;
}


UNIT_TEST_FUNCTION(void stm32f0UartHalCleanUp(void) {
    isInitialized = false;
    memset(contextArray, 0, sizeof(contextArray));
})
