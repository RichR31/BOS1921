/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32h5.h"
#include "stm32h5xx.h"

typedef struct
{
    const SPI_TypeDef* instance;
    const SPI_InitTypeDef configuration;
    const Stm32H5GpioHal mosi;
    const Stm32H5GpioHal miso;
    const Stm32H5GpioHal sclk;
    const Stm32H5GpioHal cs;
    const bool isCsManaged;
} Stm32H5SpiHal;


bool stm32h5SpiHalUnInit(const Spi* Stm32H5SpiHal);
const Spi* stm32h5SpiHalInit(const Stm32H5SpiHal* spiHal);

UNIT_TEST_FUNCTION(void stm32h5SpiHalCleanUp(void);)
