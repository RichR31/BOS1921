// Copyright © 2021 Boreas Technologies All rights reserved.
/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/i3c/i3c.h>
#include <boreasHalMcu/drivers/i2c/i2c.h>

#include "gpioStm32h5.h"
#include "stm32h5xx.h"

typedef struct
{
    I3C_HandleTypeDef handle;
    I3C_FifoConfTypeDef fifoConfig;
    I3C_CtrlConfTypeDef ctrlConfig;
    Stm32H5GpioHal sda;
    Stm32H5GpioHal scl;
    uint32_t timeout;
} Stm32H5I3cHal;

const I3cController* stm32h5I3cHalControllerInit(Stm32H5I3cHal* I3cHal);

const I2c* stm32h5I3cHalGetLegacyI2c(const I3cController* controller);

bool stm32h5I3cHalControllerUnInit(const I3cController* controller);

