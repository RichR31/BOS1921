/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/drivers/i2c/i2c.h"

typedef enum
{
    PCBNUCLEOF413ZH_GPIO_INDEX_USER_BUTTON,
    PCBNUCLEOF413ZH_GPIO_INDEX_BOS1921_GPIO0,
    PCBNUCLEOF413ZH_GPIO_INDEX_LD3_RED_LED,
    PCBNUCLEOF413ZH_GPIO_INDEX_LD1_GREEN_LED,
    PCBNUCLEOF413ZH_GPIO_INDEX_LD2_BLUE_LED,
    PCBNUCLEOF413ZH_GPIO_COUNT
} PcbNucleoF413ZHGpioIndex;

typedef enum
{
    PCBNUCLEOF413ZH_I2C_INDEX_BOS1921A = 0,
    PCBNUCLEOF413ZH_I2C_COUNT
} PcbNucleoF413ZHI2cIndex;

typedef enum
{
    LED_INDEX_LD3_RED_LED = 0,
    LED_INDEX_LD1_GREEN_LED,
    LED_INDEX_LD2_BLUE_LED,
    PCBNUCLEOF413ZH_LED_COUNT
} PcbNucleoF413ZHLedIndex;

bool pcbNucleoF413ZHInit();
const Gpio* pcbNucleoF413ZHGetGpio(PcbNucleoF413ZHGpioIndex index);
const I2c* pcbNucleoF413ZHGetI2c(PcbNucleoF413ZHI2cIndex index);
