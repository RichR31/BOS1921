/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include "pcb0483NucleoH563zi.h"

#define NBR_OF_I3C_CONTROLLER (PCB0483_NUCLEOH563ZI_I3C_COUNT)
#define NBR_OF_I3C_TARGET_PER_CONTROLLER (2)
#define NBR_OF_USB (1)
#define NBR_OF_LED (2)
#define NBR_OF_GPIO (PCB0483_NUCLEOH563ZI_GPIO_COUNT + (NBR_OF_USB * 2))

#define USB_MAX_NB_DEVICE_CLASS (1)
