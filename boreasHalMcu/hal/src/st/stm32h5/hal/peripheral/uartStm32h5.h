/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/uart/uart.h"
#include "gpioStm32h5.h"
#include "mcuPeripheralDef.h"
#include "stm32h5xx.h"


typedef struct
{
    const USART_TypeDef* instance;
    const UART_InitTypeDef configuration;
    const UART_AdvFeatureInitTypeDef advConfiguration;
    Stm32H5GpioHal rx;
    Stm32H5GpioHal tx;
} Stm32H5UartHal;

const Uart* stm32h5UartHalInit(const Stm32H5UartHal* uartHal);

void stm32h5UartHalDeInit(const Uart* uart);

UNIT_TEST_FUNCTION(void stm32h5UartHalCleanUp(void);)
