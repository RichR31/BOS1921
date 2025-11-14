/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <stdint.h>
#include <stm32u5xx.h>

#include "boreasUtils/unitTest.h"
#include "stm32u5xx_hal_gpio.h"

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
} Stm32U5GpioHal;

const Gpio* stm32u5GpioHalInit(const Stm32U5GpioHal* gpioHal);

bool stm32u5GpioHalInitRaw(const Stm32U5GpioHal* gpioHal);

bool stm32u5GpioHalUnInit(const Gpio* gpio);


UNIT_TEST_FUNCTION(void stm32u5GpioHalCleanUp(void);)
