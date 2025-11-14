/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32f4.h"
#include "stm32f4xx_hal_spi.h"

typedef struct
{
    const SPI_TypeDef* instance;
    const SPI_InitTypeDef configuration;
    const Stm32F4GpioHal mosi;
    const Stm32F4GpioHal miso;
    const Stm32F4GpioHal sclk;
    const Stm32F4GpioHal cs;
    const bool isCsManaged;
} Stm32F4SpiHal;

bool stm32f4SpiHalUnInit(const Spi* spi);
const Spi* stm32f4SpiHalInit(const Stm32F4SpiHal* def);

UNIT_TEST_FUNCTION(void stm32f4SpiHalCleanUp(void);)
