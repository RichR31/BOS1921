/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include "pcb0305.h"

#define NBR_OF_I2C (PCB0305_I2C_COUNT)
#define NBR_OF_SPI (PCB0305_SPI_COUNT)
#define NBR_OF_LED (PCB0305_LED_COUNT)
#define NBR_OF_RGB_LED (PBC0305_RGB_LED_COUNT)
#define NBR_OF_USB (1)
#define USB_MAX_NB_DEVICE_CLASS (4)
#define NBR_OF_BUTTON (1)
#define NBR_OF_GPIO (PCB0305_GPIO_COUNT + PCB0305_LED_COUNT + NBR_OF_BUTTON)
