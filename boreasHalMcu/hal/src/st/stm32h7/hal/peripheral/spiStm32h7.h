/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32h7.h"

typedef struct
{
    const SPI_TypeDef* instance;
    const SPI_InitTypeDef configuration;
    const Stm32H7GpioHal mosi;
    const Stm32H7GpioHal miso;
    const Stm32H7GpioHal sclk;
    const Stm32H7GpioHal cs;
    const bool isCsManaged;
} Stm32H7SpiHal;


bool stm32h7SpiHalUnInit(const Spi* const spi);
const Spi* stm32h7SpiHalInit(const Stm32H7SpiHal* spiHal);

UNIT_TEST_FUNCTION(void stm32h7SpiHalCleanUp(void);)
