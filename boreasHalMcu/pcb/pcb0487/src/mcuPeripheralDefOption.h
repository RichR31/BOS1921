/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "pcb0487.h"

#define NBR_OF_BUTTON (1)
#define NBR_OF_I2C (PCB0487_I2C_COUNT)
#define NBR_OF_SPI (PCB0487_SPI_COUNT)
#define NBR_OF_USB (1)
#define USB_MAX_NB_DEVICE_CLASS (4)
#define NBR_OF_LED (PCB0487_LED_COUNT)
#define NBR_OF_GPIO (PCB0487_GPIO_COUNT + PCB0487_LED_COUNT + NBR_OF_BUTTON)
