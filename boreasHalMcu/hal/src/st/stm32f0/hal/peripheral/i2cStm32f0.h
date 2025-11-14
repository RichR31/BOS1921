// Copyright © 2021 Boreas Technologies All rights reserved.
/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasUtils/unitTest.h>

#include "boreasHalMcu/drivers/i2c/i2c.h"
#include "boreasHalMcu/drivers/i2c/i2cSlave.h"
#include "gpioStm32f0.h"
#include "stm32f0xx.h"

typedef enum
{
    I2C_MODE_STANDARD = 0,
} I2cMode;

typedef union
{
    void* data;
    I2C_TypeDef* i2c;
} I2cTypeDef;

typedef union
{
    I2C_InitTypeDef i2c;
} I2cInitTypeDef;

typedef struct
{
    const I2cMode mode;
    const HAL_I2C_ModeTypeDef type;
    const I2cTypeDef instance;
    I2cInitTypeDef configuration;
    const uint32_t timeout;
    const Stm32F0GpioHal scl;
    const Stm32F0GpioHal sda;
} Stm32F0I2cHal;

const I2c* stm32f0I2cHalInit(const Stm32F0I2cHal* i2cHal);

const I2CSlave* stm32f0I2cSlaveHalInit(const Stm32F0I2cHal* i2cHal);

bool stm32f0I2cHalUnInit(const I2c* i2c);

bool stm32f0I2cSlaveHalUnInit(const I2CSlave* i2c);

UNIT_TEST_FUNCTION(void stm32f0I2cHalCleanUp(void);)
