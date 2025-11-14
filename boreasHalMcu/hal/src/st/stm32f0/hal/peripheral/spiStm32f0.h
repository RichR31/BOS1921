/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stm32f0xx.h>

#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32f0.h"

typedef struct
{
    const SPI_TypeDef* instance;
    const SPI_InitTypeDef configuration;
    const Stm32F0GpioHal mosi;
    const Stm32F0GpioHal miso;
    const Stm32F0GpioHal sclk;
    const Stm32F0GpioHal cs;
    const bool isCsManaged;
} Stm32F0SpiHal;

bool stm32f0SpiHalUnInit(const Spi* spi);
const Spi* stm32f0SpiHalInit(const Stm32F0SpiHal* spiHal);

UNIT_TEST_FUNCTION(void stm32f0SpiHalCleanUp(void);)
