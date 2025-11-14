/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>

#include "boreasUtils/unitTest.h"
#include "stm32h5xx.h"

typedef struct
{
    uint8_t irqNumber;
    uint8_t irqPriority;
    uint8_t irqSubPriority;
} GPIO_Isr;

typedef struct
{
    GPIO_TypeDef* ioPort;
    GPIO_InitTypeDef ioDef;
    GPIO_PinState initState;
    GPIO_Isr ioIsr;
} Stm32H5GpioHal;

const Gpio* stm32h5GpioHalInit(const Stm32H5GpioHal* gpioHal);

bool stm32h5GpioHalInitRaw(const Stm32H5GpioHal* gpioHal);

bool stm32h5GpioHalUnInit(const Gpio* gpio);

UNIT_TEST_FUNCTION(void stm32h5GpioHalCleanUp(void);)
