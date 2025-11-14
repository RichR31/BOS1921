/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32g0.h"
#include "mcuPeripheralDef.h"
#include "stm32g0xx.h"

typedef struct
{
    const SPI_TypeDef* instance;
    const SPI_InitTypeDef configuration;
    const Stm32G0GpioHal mosi;
    const Stm32G0GpioHal miso;
    const Stm32G0GpioHal sclk;
    const Stm32G0GpioHal cs;
    const bool isCsManaged;
} Stm32G0SpiHal;

bool stm32G0SpiHalUnInit(const Spi* spi);
const Spi* stm32G0SpiHalInit(const Stm32G0SpiHal* spiHal);
UNIT_TEST_FUNCTION(void stm32f0SpiHalCleanUp(void);)
