/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <stdbool.h>
#include <stdint.h>

#include "boreasUtils/unitTest.h"
#include "stm32g0xx.h"

typedef struct
{
    uint8_t irqNumber;
    uint8_t irqPriority;
    uint8_t irqSubPriority;
} GPIO_Isr;

/**
 *
 */
typedef struct
{
    GPIO_TypeDef* ioPort;
    GPIO_InitTypeDef ioDef;
    GPIO_PinState initState;
    GPIO_Isr ioIsr;
} Stm32G0GpioHal;

const Gpio* stm32g0GpioHalInit(const Stm32G0GpioHal* gpioHal);

bool stm32g0GpioHalInitRaw(const Stm32G0GpioHal* gpioHal);

bool stm32g0GpioHalUnInit(const Gpio* gpio);

UNIT_TEST_FUNCTION(void stm32g0GpioHalCleanUp(void);)
