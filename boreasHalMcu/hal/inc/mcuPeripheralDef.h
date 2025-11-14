/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef UNIT_TEST
#include "boreasUtils/unitTest.h"
#endif

#if __has_include("mcuPeripheralDefOption.h")
#include "mcuPeripheralDefOption.h"
#endif

#ifndef NBR_OF_ADC
#define NBR_OF_ADC 0
#endif

#ifndef NBR_OF_TIMER
#define NBR_OF_TIMER 0
#endif

#ifndef NBR_OF_I2C
#define NBR_OF_I2C 0
#endif

#ifndef NBR_OF_I3C_CONTROLLER
#define NBR_OF_I3C_CONTROLLER 0
#endif

#ifndef NBR_OF_I3C_TARGET_PER_CONTROLLER
#define NBR_OF_I3C_TARGET_PER_CONTROLLER 0
#endif

#ifndef NBR_OF_UART
#define NBR_OF_UART 0
#endif

#ifndef NBR_OF_GPIO
#define NBR_OF_GPIO 0
#endif

#ifndef NBR_OF_SPI
#define NBR_OF_SPI 0
#endif

#ifndef NBR_OF_USB
#define NBR_OF_USB 0
#endif

#ifndef NBR_OF_ADC_CHANNELS
#define NBR_OF_ADC_CHANNELS 0
#endif

#ifndef USB_MAX_NB_DEVICE_CLASS
#define USB_MAX_NB_DEVICE_CLASS (0)
#endif

#ifndef NBR_OF_LED
#define NBR_OF_LED 0
#endif

#ifndef NBR_OF_RGB_LED
#define NBR_OF_RGB_LED 0
#endif

#ifndef NBR_OF_BUTTON
#define NBR_OF_BUTTON 0
#endif
