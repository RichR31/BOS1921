/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/drivers/i2c/i2c.h"

typedef enum
{
    PCBNUCLEOG071RB_GPIO_INDEX_USER_BUTTON,
    PCBNUCLEOG071RB_GPIO_INDEX_BOS1921_GPIO0,
    PCBNUCLEOG071RB_GPIO_COUNT
} PcbNucleoFG071RBGpioIndex;

typedef enum
{
    PCBNUCLEOG071RB_I2C_INDEX_BOS1921A = 0,
    PCBNUCLEOG071RB_I2C_COUNT
} PcbNucleoG071RBI2cIndex;

bool pcbNucleoG071RBInit();
const Gpio* pcbNucleoG071RBGetGpio(PcbNucleoFG071RBGpioIndex index);
const I2c* pcbNucleoG071RBGetI2c(PcbNucleoG071RBI2cIndex index);
