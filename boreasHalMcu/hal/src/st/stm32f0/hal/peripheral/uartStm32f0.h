/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/uart/uart.h"
#include "gpioStm32f0.h"
#include "stm32f0xx.h"

typedef struct
{
    const USART_TypeDef* instance;
    const UART_InitTypeDef configuration;
    const UART_AdvFeatureInitTypeDef advConfiguration;
    const Stm32F0GpioHal rx;
    const Stm32F0GpioHal tx;
} Stm32F0UartHal;

/**
 * Initialize a UART and return its instance.
 *
 * @param uartHal UART HAL configuration structure
 *
 * @return UART instance if initialization succeeded, otherwise NULL.
 */
const Uart* stm32f0UartHalInit(const Stm32F0UartHal* uartHal);


/**
 * Deinitialize a UART instance.
 *
 * @param uart  UART instance
 */
bool stm32f0UartHalUnInit(const Uart* uart);

UNIT_TEST_FUNCTION(void stm32f0UartHalCleanUp(void);)
