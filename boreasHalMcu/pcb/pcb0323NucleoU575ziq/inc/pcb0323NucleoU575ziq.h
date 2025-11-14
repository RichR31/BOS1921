/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <boreasHalMcu/drivers/i2c/i2c.h>
#include <boreasHalMcu/drivers/spi/spi.h>
#include <boreasHalMcu/drivers/usb/usb.h>

typedef enum
{
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PB11,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PC8,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PF13,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PE9,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PE11,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PF14,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PF15,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PB2,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PC6,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PD8,

    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PE13_GPIO_BOS,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PD15_FPGA_UC_IO1,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_PF3_FPGA_UC_IO2,
    PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_D2_RED_LED,
    PCB0323_NUCLEOU575ZIQ_GPIO_COUNT,
} Pcb0323NucleoU575ziqGpioIndex;

typedef enum
{
    PCB0323_NUCLEOU575ZIQ_I2C_INDEX_I2C3 = 0,
    PCB0323_NUCLEOU575ZIQ_I2C_COUNT
} Pcb0323NucleoU575ziqI2cIndex;

typedef enum
{
    PCB0323_NUCLEOU575ZIQ_SPI_INDEX_SPI1 = 0,
    PCB0323_NUCLEOU575ZIQ_SPI_COUNT
} Pcb0323NucleoU575ziqSpiIndex;

bool pcb0323NucleoU575ziqInit();
const Gpio* pcb0323NucleoU575ziqGetGpio(Pcb0323NucleoU575ziqGpioIndex index);
const I2c* pcb0323NucleoU575ziqGetI2c(Pcb0323NucleoU575ziqI2cIndex index);
const Spi* pcb0323NucleoU575ziqGetSpi(Pcb0323NucleoU575ziqSpiIndex index);
const Usb* pcb0323NucleoU575ziqGetUsb(void);
