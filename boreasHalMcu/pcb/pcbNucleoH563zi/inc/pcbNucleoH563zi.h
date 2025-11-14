/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/drivers/i2c/i2c.h"
#include "boreasHalMcu/drivers/i3c/i3c.h"
#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasHalMcu/drivers/usb/usb.h"

typedef enum
{
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PB2_ISR = 0,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PG3_ISR,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PC7,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PG2,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PB7,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PC13_ISR,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PF5,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PG12,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PG14,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PG0,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PG1,
    PCB_NUCLEO_H563ZI_GPIO_INDEX_PG4,
    PCB_NUCLEO_H563ZI_GPIO_COUNT
} PcbNucleoH563ziGpioIndex;

typedef enum
{
    PCB_NUCLEO_H563ZI_I2C_INDEX_I2C2 = 0,
    PCB_NUCLEO_H563ZI_I2C_COUNT
} PcbNucleoH563ziI2cIndex;

typedef enum
{
    PCB_NUCLEO_H563ZI_I3C_INDEX_I3C1 = 0,
    PCB_NUCLEO_H563ZI_I3C_COUNT
} PcbNucleoH563ziI3cIndex;

typedef enum
{
    PCB_NUCLEO_H563ZI_SPI_INDEX_SPI1 = 0,
    PCB_NUCLEO_H563ZI_SPI_COUNT
} PcbNucleoH563ziSpiIndex;

bool pcbNucleoH563ziInit();
const Gpio* pcbNucleoH563ziGetGpio(PcbNucleoH563ziGpioIndex index);
const I2c* pcbNucleoH563ziGetI2c(PcbNucleoH563ziI2cIndex index);
const I3cController* pcbNucleoH563ziGetI3cController(PcbNucleoH563ziI3cIndex index);
const Spi* pcbNucleoH563ziGetSpi(PcbNucleoH563ziSpiIndex index);
const Usb* pcbNucleoH563ziGetUsb(void);
