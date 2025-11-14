/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <boreasHalMcu/drivers/i3c/i3c.h>
#include <boreasHalMcu/drivers/spi/spi.h>
#include <boreasHalMcu/drivers/usb/usb.h>

typedef enum
{
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PA5_IO_BOS,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PG9_IO_BOS,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PB5_IO_SH_2_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PD14_IO_SH_1_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PD15_IO_FLK_UP_2_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PF3_IO_FLK_DN_2_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PG12_IO_SLK_UP_2_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PE9_IO_SLK_DN_2_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PE11_IO_FLK_DN_1_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PE14_IO_FLK_UP_1_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PE13_IO_SLK_DN_1_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_INDEX_PG14_IO_SLK_UP_1_3V3,
    PCB0483_NUCLEOH563ZI_GPIO_COUNT,

} Pcb0483NucleoH563ziGpioIndex;

typedef enum
{
    PCB0483_NUCLEOH563ZI_I3C_INDEX_I3C1 = 0,
    PCB0483_NUCLEOH563ZI_I3C_COUNT
} Pcb0483NucleoH563ziI3cIndex;

bool pcb0483NucleoH563ziInit(void);
const Gpio* pcb0483NucleoH563ziGetGpio(Pcb0483NucleoH563ziGpioIndex index);
const I3cController* pcb0483NucleoH563ziGetI3cController(Pcb0483NucleoH563ziI3cIndex index);
const Usb* pcb0483NucleoH563ziGetUsb(void);
