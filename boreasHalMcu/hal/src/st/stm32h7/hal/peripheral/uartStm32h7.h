/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/uart/uart.h"
#include "gpioStm32h7.h"

typedef struct
{
    const USART_TypeDef* instance;
    const UART_InitTypeDef configuration;
    const UART_AdvFeatureInitTypeDef advConfiguration;
    const Stm32H7GpioHal rx;
    const Stm32H7GpioHal tx;
} Stm32H7UartHal;


const Uart* stm32h7UartHalInit(const Stm32H7UartHal* uartHal);

void stm32h7UartHalDeInit(const Uart* uart);

UNIT_TEST_FUNCTION(void stm32h7UartHalCleanUp(void);)
