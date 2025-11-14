/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "pcb0273.h"

#define NBR_OF_I2C (PCB0273_I2C_COUNT)
#define NBR_OF_LED (PCB0273_LED_COUNT)
#define NBR_OF_SPI (PCB0273_SPI_COUNT)
#define NBR_OF_BUTTON (1)
#define NBR_OF_USB (1)
#define USB_MAX_NB_DEVICE_CLASS (4)
#define NBR_OF_GPIO (PCB0273_GPIO_COUNT + PCB0273_LED_COUNT + NBR_OF_BUTTON)
#define NBR_OF_PCA9535 (1)
#define NBR_OF_IO_EXPANDER_GPIO (12)

#define HSE_VALUE ((uint32_t)12000000U)
