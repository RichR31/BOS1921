// Copyright © 2021 Boreas Technologies All rights reserved.
/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/i2c/i2c.h>

#include "boreasHalMcu/drivers/i2c/i2cSlave.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32f4.h"
#include "stm32f4xx.h"

typedef enum
{
    I2C_MODE_STANDARD = 0,
    I2C_MODE_FAST_MODE_PLUS,
} I2cMode;

typedef union
{
    void* data;
    I2C_TypeDef* i2c;
    FMPI2C_TypeDef* i2cfmp;
} I2cTypeDef;

typedef union
{
    I2C_InitTypeDef i2c;
    FMPI2C_InitTypeDef i2cfmp;
} I2cInitTypeDef;

typedef struct
{
    I2cMode mode;
    HAL_I2C_ModeTypeDef type;
    I2cTypeDef instance;
    I2cInitTypeDef configuration;
    uint32_t timeout;
    Stm32F4GpioHal scl;
    Stm32F4GpioHal sda;
} Stm32F4I2cHal;

const I2c* stm32f4I2cHalInit(const Stm32F4I2cHal* i2cHal);

const I2CSlave* stm32f4I2cSlaveHalInit(const Stm32F4I2cHal* i2cHal);

UNIT_TEST_FUNCTION(void stm32f4I2cHalCleanUp(void);)
