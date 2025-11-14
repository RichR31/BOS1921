/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32u5.h"
#include "stm32u5xx_hal_spi.h"

typedef struct
{
    const SPI_TypeDef* instance;
    const SPI_InitTypeDef configuration;
    const Stm32U5GpioHal mosi;
    const Stm32U5GpioHal miso;
    const Stm32U5GpioHal sclk;
    const Stm32U5GpioHal cs;
    const bool isCsManaged;
} Stm32U5SpiHal;

bool stm32u5SpiHalUnInit(const Spi* spi);
const Spi* stm32u5SpiHalInit(const Stm32U5SpiHal* spiHal);

UNIT_TEST_FUNCTION(void stm32u5SpiHalCleanUp(void);)
