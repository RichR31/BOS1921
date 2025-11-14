/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include "pcbNucleoH563zi.h"

#define NBR_OF_I2C (PCB_NUCLEO_H563ZI_I2C_COUNT)
#define NBR_OF_I3C_CONTROLLER (PCB_NUCLEO_H563ZI_I3C_COUNT)
#define NBR_OF_I3C_TARGET_PER_CONTROLLER (2)
#define NBR_OF_SPI (PCB_NUCLEO_H563ZI_SPI_COUNT)
#define NBR_OF_USB (1)
#define NBR_OF_BUTTON (1)
#define USB_MAX_NB_DEVICE_CLASS (4)
#define NBR_OF_GPIO (PCB_NUCLEO_H563ZI_GPIO_COUNT + NBR_OF_BUTTON)
