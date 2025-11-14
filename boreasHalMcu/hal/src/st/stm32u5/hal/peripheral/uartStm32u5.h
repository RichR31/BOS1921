/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once
#include <boreasUtils/unitTest.h>

#include "boreasHalMcu/drivers/uart/uart.h"
#include "gpioStm32u5.h"

typedef struct
{
    const USART_TypeDef* instance;
    const UART_InitTypeDef configuration;
    const UART_AdvFeatureInitTypeDef advConfiguration;
    const Stm32U5GpioHal rx;
    const Stm32U5GpioHal tx;
} Stm32U5UartHal;

const Uart* stm32u5UartHalInit(const Stm32U5UartHal* uartHal);

void stm32u5UartHalDeInit(const Uart* uart);

UNIT_TEST_FUNCTION(void stm32u5UartHalCleanUp(void);)
