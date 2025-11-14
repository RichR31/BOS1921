// Copyright © 2021 Boreas Technologies All rights reserved.
/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once


#include <boreasHalMcu/drivers/i2c/i2c.h>

#include "boreasHalMcu/drivers/i2c/i2cSlave.h"
#include "gpioStm32h5.h"
#include "stm32h5xx.h"

typedef enum
{
    I2C_MODE_STANDARD = 0,
    I2C_MODE_FAST_MODE_PLUS,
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
    I2cMode mode;
    HAL_I2C_ModeTypeDef type;
    I2cTypeDef instance;
    I2cInitTypeDef configuration;
    uint32_t timeout;
    const Stm32H5GpioHal scl;
    const Stm32H5GpioHal sda;
} Stm32H5I2cHal;

const I2c* stm32h5I2cHalInit(const Stm32H5I2cHal* i2cHal);

const I2CSlave* stm32h5I2cSlaveHalInit(const Stm32H5I2cHal* i2cHal);
