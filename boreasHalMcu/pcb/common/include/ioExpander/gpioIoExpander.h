/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdint.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "ioExpander/ioExpander.h"

typedef struct
{
    uint8_t channel;
    GpioDirection direction;
    GpioState initState;
    IoExpenderPolarity interruptPolarity;
} GpioIoExpanderConf;

const Gpio* gpioIoExpanderInit(const IoExpanderDriver* ioExpanderDriver, const GpioIoExpanderConf* conf);
bool gpioIoExpanderUnInit(const Gpio* gpio);
