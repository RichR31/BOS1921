// /*
//  * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
//  * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
// */
//
// #include <string.h>
//
// #include "boreasUtils/unitTest.h"
// #include "stm32h5xx_hal_rcc.h"
// #include "boreasHalMcu/drivers/uart/uart.h"
// #include "boreasUtils/mathUtils.h"
// #include "uartStm32h5.h"
// #include "boreasUtils/data.h"
// #include "boreasUtils/circularBuffer.h"
// #include "mcuPeripheralDef.h"
// #include "stm32h5/hal/peripheral/uartStm32h5Def.h"
// #include "stm32h5/hal/stm32h5HalDef.h"
//
// typedef struct
// {
//     bool isAllocated;
//
//     const UartHal* hal;
//     Uart driver;
//     UART_HandleTypeDef handle;
//
//     uint8_t rxByte;
//     uint32_t rxBuffer[50];
//     CircularBuffer cBuf;
// } Context;
//
// static const Uart uartDriverDef;
//
// static bool isInitialized = false;
// static Context contextArray[NBR_OF_UART];
//
// /*
//  * Private Section
//  */
//
// static bool isValidPtr(uintptr_t ptr);
//
// static void initializeCtx(void);
//
// static void initDriverFct(Uart* const driver);
// static bool initPortClock(const UartHal* const uartHal);
// static Context* const getContextFromHal(const UartHal* const uartHal);
// static Context* const acquireContext(const UartHal* const uartHal);
//
// static bool isValidPtr(uintptr_t ptr)
// {
//     return ((ptr >= ((uintptr_t) contextArray)) && (ptr < (((uintptr_t) contextArray) + sizeof(contextArray))));
// }
//
// static void initializeCtx(void)
// {
//     memset(contextArray, 0, sizeof(contextArray));
//     isInitialized = true;
// }
//
// static void initDriverFct(Uart* const driver)
// {
//     memcpy(driver, &uartDriverDef, sizeof(uartDriverDef));
// }
//
// static bool initPortClock(const UartHal* const uartHal)
// {
//
//     if (uartHal->instance == USART1)
//     {
//         __HAL_RCC_USART1_CLK_ENABLE();
//         HAL_NVIC_SetPriority(USART1_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(USART1_IRQn);
//     }
//     else if (uartHal->instance == USART2)
//     {
//         __HAL_RCC_USART2_CLK_ENABLE();
//         HAL_NVIC_SetPriority(USART2_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(USART2_IRQn);
//     }
//     else if (uartHal->instance == USART3)
//     {
//         __HAL_RCC_USART3_CLK_ENABLE();
//         HAL_NVIC_SetPriority(USART3_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(USART3_IRQn);
//     }
//     else if (uartHal->instance == UART4)
//     {
//         __HAL_RCC_UART4_CLK_ENABLE();
//         HAL_NVIC_SetPriority(UART4_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(UART4_IRQn);
//     }
//     else if (uartHal->instance == UART5)
//     {
//         __HAL_RCC_UART5_CLK_ENABLE();
//         HAL_NVIC_SetPriority(UART5_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(UART5_IRQn);
//     }
//     else if (uartHal->instance == UART7)
//     {
//         __HAL_RCC_UART7_CLK_ENABLE();
//         HAL_NVIC_SetPriority(UART7_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(UART7_IRQn);
//     }
//     else if (uartHal->instance == UART8)
//     {
//         __HAL_RCC_UART8_CLK_ENABLE();
//         HAL_NVIC_SetPriority(UART8_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(UART8_IRQn);
//     }
//     else if (uartHal->instance == UART9)
//     {
//         __HAL_RCC_UART9_CLK_ENABLE();
//         HAL_NVIC_SetPriority(UART9_IRQn, 7, 0);
//         HAL_NVIC_EnableIRQ(UART9_IRQn);
//     }
//     else
//     {
//         return false;
//     }
//
//     return true;
// }
//
// static bool deInitPortClock(const UartHal* const uartHal)
// {
//
//     if (uartHal->instance == USART1)
//     {
//         __HAL_RCC_USART1_CLK_DISABLE();
//         HAL_NVIC_DisableIRQ(USART1_IRQn);
//     }
//     else if (uartHal->instance == USART2)
//     {
//         __HAL_RCC_USART2_CLK_DISABLE();
//
//         HAL_NVIC_DisableIRQ(USART2_IRQn);
//     }
//     else if (uartHal->instance == USART3)
//     {
//         __HAL_RCC_USART3_CLK_DISABLE();
//
//         HAL_NVIC_DisableIRQ(USART3_IRQn);
//     }
//     else if (uartHal->instance == UART4)
//     {
//         __HAL_RCC_UART4_CLK_DISABLE();
//
//         HAL_NVIC_DisableIRQ(UART4_IRQn);
//     }
//     else if (uartHal->instance == UART5)
//     {
//         __HAL_RCC_UART5_CLK_DISABLE();
//
//         HAL_NVIC_DisableIRQ(UART5_IRQn);
//     }
//     else if (uartHal->instance == UART7)
//     {
//         __HAL_RCC_UART7_CLK_DISABLE();
//
//         HAL_NVIC_DisableIRQ(UART7_IRQn);
//     }
//     else if (uartHal->instance == UART8)
//     {
//         __HAL_RCC_UART8_CLK_DISABLE();
//
//         HAL_NVIC_DisableIRQ(UART8_IRQn);
//     }
//     else if (uartHal->instance == UART9)
//     {
//         __HAL_RCC_UART9_CLK_DISABLE();
//
//         HAL_NVIC_DisableIRQ(UART9_IRQn);
//     }
//     else
//     {
//         return false;
//     }
//
//     return true;
// }
//
// static int32_t convertToArmReturnCode(HAL_StatusTypeDef status)
// {
//     uint32_t res = ARM_DRIVER_ERROR;
//
//     switch (status)
//     {
//         case HAL_OK:
//             res = ARM_DRIVER_OK;
//             break;
//         case HAL_ERROR:
//             res = ARM_DRIVER_ERROR;
//             break;
//         case HAL_BUSY:
//             res = ARM_DRIVER_ERROR_BUSY;
//             break;
//         case HAL_TIMEOUT:
//             res = ARM_DRIVER_ERROR_TIMEOUT;
//             break;
//     }
//     return res;
// }
//
// static Context* const acquireContext(const UartHal* const uartHal)
// {
//     if (uartHal->instance != USART1 && uartHal->instance != USART2 && uartHal->instance != USART3
//         && uartHal->instance != UART4 && uartHal->instance != UART5)
//     {
//         return NULL;
//     }
//
//     Context* ctx = getContextFromHal(uartHal);
//
//     for (uint8_t index = 0; ctx == NULL && index < DATA_ARRAY_LENGTH(contextArray); index++)
//     {
//         Context* currentCtx = &contextArray[index];
//
//         if (currentCtx->isAllocated == false)
//         {
//             currentCtx->hal = uartHal;
//             initDriverFct(&currentCtx->driver);
//             currentCtx->isAllocated = true;
//
//             currentCtx->cBuf = CircularBufferCreate((uint8_t*) currentCtx->rxBuffer, sizeof(currentCtx->rxBuffer));
//
//             currentCtx->handle.Instance = (USART_TypeDef*) uartHal->instance;
//             currentCtx->handle.Init = uartHal->configuration;
//             currentCtx->handle.AdvancedInit = uartHal->advConfiguration;
//
//             if (!initPortClock(uartHal))
//             {
//                 break;
//             }
//
//             HAL_StatusTypeDef status = HAL_UART_Init(&currentCtx->handle);
//
//             if (status == HAL_OK)
//             {
//                 ctx = currentCtx;
//             }
//             else
//             {
//                 memset(currentCtx, 0, sizeof(*currentCtx));
//             }
//         }
//     }
//
//     return ctx;
// }
//
// static Context* const getContextFromHal(const UartHal* const uartHal)
// {
//     for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
//     {
//         if (contextArray[index].isAllocated && contextArray[index].hal == uartHal)
//         {
//             return &contextArray[index];
//         }
//     }
//     return NULL;
// }
//
// static Context* const getContextFromInstance(const USART_TypeDef* instance)
// {
//     for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
//     {
//         if (contextArray[index].isAllocated && contextArray[index].hal->instance == instance)
//         {
//             return &contextArray[index];
//         }
//     }
//     return NULL;
// }
//
// /*
//  * Public Section
//  */
//
// const Uart* stm32h5UartHalInit(const UartHal* const uartHal)
// {
//     assert_param(uartHal != NULL);
//
//     if (uartHal == NULL)
//     {
//         return false;
//     }
//
//     if (!isInitialized)
//     {
//         initializeCtx();
//     }
//
//     Context* ctx = acquireContext(uartHal);
//
//     assert_param(ctx != NULL);
//
//     if (ctx == NULL)
//     {
//         return false;
//     }
//
//     HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);
//
//     return &ctx->driver;
// }
//
// bool stm32f0UartHalUnInit(const Uart* uart)
// {
//     assert_param(uart != NULL);
//     assert_param(isValidPtr((uintptr_t) uart));
//
//     if (isValidPtr((uintptr_t) uart) == false)
//     {
//         return false;
//     }
//
//     Context* ctx = container_of(uart, Context, driver);
//
//     deInitPortClock(ctx->hal);
//
//     HAL_UART_AbortReceive_IT(&ctx->handle);
//     HAL_UART_DeInit(&ctx->handle);
//
//     memset(ctx, 0, sizeof(*ctx));
//
//     return true;
// }
//
// /*
//  * Private Section
//  */
//
// static int32_t uartHalEnable(const Uart* uart)
// {
//     assert_param(uart != NULL);
//     assert_param(isValidPtr((uintptr_t) uart));
//
//     if (uart == NULL || isValidPtr((uintptr_t) uart) == false)
//     {
//         return ARM_DRIVER_ERROR_PARAMETER;
//     }
//
//     Context* ctx = container_of(uart, Context, driver);
//
//     HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);
//
//     return ARM_DRIVER_OK;
// }
//
// static int32_t uartHalDisable(const Uart* uart)
// {
//     assert_param(uart != NULL);
//     assert_param(isValidPtr((uintptr_t) uart));
//
//     if (uart == NULL || isValidPtr((uintptr_t) uart) == false)
//     {
//         return ARM_DRIVER_ERROR_PARAMETER;
//     }
//
//     Context* ctx = container_of(uart, Context, driver);
//
//     HAL_UART_AbortReceive_IT(&ctx->handle);
//
//     return ARM_DRIVER_OK;
// }
//
// static int32_t uartHalRead(const Uart* uart, void* data, size_t dataSize)
// {
//     assert_param(uart != NULL);
//     assert_param(data != NULL);
//     assert_param(isValidPtr((uintptr_t) uart));
//
//     if (uart == NULL || data == NULL || isValidPtr((uintptr_t) uart) == false)
//     {
//         return ARM_DRIVER_ERROR_PARAMETER;
//     }
//
//     if (dataSize == 0)
//     {
//         return ARM_DRIVER_OK;
//     }
//
//     Context* ctx = container_of(uart, Context, driver);
//
//     HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);
//
//     if (CircularBufferGetDataSize(ctx->cBuf) == 0)
//     {
//         return ARM_DRIVER_OK;
//     }
//
//     task_enter_critical();
//
//     size_t copyLength = MIN(dataSize, CircularBufferGetDataSize(ctx->cBuf));
//     CircularBufferDequeue(ctx->cBuf, copyLength, data);
//
//     task_exit_critical();
//
//     return copyLength;
// }
//
// static int32_t uartHalSend(const Uart* uart, const void* data, size_t dataSize)
// {
//
//     assert_param(uart != NULL);
//     assert_param(data != NULL);
//     assert_param(isValidPtr((uintptr_t) uart));
//
//     if (uart == NULL || data == NULL || isValidPtr((uintptr_t) uart) == false)
//     {
//         return ARM_DRIVER_ERROR_PARAMETER;
//     }
//
//     if (dataSize == 0)
//     {
//         return ARM_DRIVER_OK;
//     }
//
//     Context* ctx = container_of(uart, Context, driver);
//
//     HAL_StatusTypeDef result = HAL_UART_Transmit(&ctx->handle, (void*) data, dataSize, 1000);
//
//     return convertToArmReturnCode(result);
// }
//
// static const Uart uartDriverDef = {
//     uartHalEnable,
//     uartHalDisable,
//     NULL,
//     uartHalRead,
//     uartHalSend,
// };
//
// static Context* findContext(USART_TypeDef* instance)
// {
//     for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
//     {
//         if (contextArray[index].isAllocated && contextArray[index].handle.Instance == instance)
//         {
//             return &contextArray[index];
//         }
//     }
//
//     return NULL;
// }
//
// void HAL_UART_ErrorCallback(UART_HandleTypeDef* huart)
// {
//     Context* ctx = findContext(huart->Instance);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     huart->ErrorCode = HAL_UART_ERROR_NONE;
//     HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);
// }
//
// void HAL_UART_RxCpltCallback(UART_HandleTypeDef* huart)
// {
//     Context* ctx = findContext(huart->Instance);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     if (CircularBufferGetAvailableSpace(ctx->cBuf) > 0)
//     {
//         CircularBufferEnqueue(ctx->cBuf, &ctx->rxByte, 1);
//     }
//
//     HAL_UART_Receive_IT(&ctx->handle, &ctx->rxByte, 1);
// }
//
// void USART1_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(USART1);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// void USART2_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(USART2);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// void USART3_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(USART3);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// void UART4_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(UART4);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// void UART5_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(UART5);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// void UART7_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(UART7);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// void UART8_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(UART8);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// void UART9_IRQHandler(void)
// {
//     Context* const ctx = getContextFromInstance(UART9);
//
//     if (ctx == NULL)
//     {
//         return;
//     }
//
//     HAL_UART_IRQHandler(&ctx->handle);
// }
//
// UNIT_TEST_FUNCTION(
//     void stm32h5UartHalCleanUp(void)
//     {
//         isInitialized = false;
//         memset(contextArray, 0, sizeof(contextArray));
//     })
