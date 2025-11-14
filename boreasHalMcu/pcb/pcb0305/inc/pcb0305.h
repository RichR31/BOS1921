/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <boreasHalMcu/drivers/i2c/i2c.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <boreasHalMcu/drivers/spi/spi.h>
#include <boreasHalMcu/drivers/usb/usb.h>

#include "boreasHalMcu/drivers/led/rgbLed.h"

typedef enum
{
    PCB0305_GPIO_INDEX_BOS_SYNC_GPIO,
    PCB0305_GPIO_INDEX_FLASH_HOLD,
    PCB0305_GPIO_INDEX_IO0,
    PCB0305_GPIO_INDEX_IO1,
    PCB0305_GPIO_INDEX_IO2,
    PCB0305_GPIO_INDEX_IO3,
    PCB0305_GPIO_INDEX_USER_BUTTON,
    PCB0305_GPIO_INDEX_VDDIO_CONTROL,
    PCB0305_GPIO_INDEX_VBUS_CONTROL,
    PCB0305_GPIO_INDEX_BOS1921A_GPIO,
    PCB0305_GPIO_INDEX_BOS1921B_GPIO,
    PCB0305_GPIO_COUNT
} Pcb0305GpioIndex;

typedef enum
{
    PCB0305_I2C_INDEX_BOS1921A = 0,
    PCB0305_I2C_INDEX_BOS1921B,
    PCB0305_I2C_COUNT
} Pcb0305I2cIndex;

typedef enum
{
    PCB0305_SPI_INDEX_FLASH = 0,
    PCB0305_SPI_COUNT
} Pcb0305SpiIndex;

typedef enum
{
    PCB0305_LED_INDEX_D1_RED_LED = 0,
    PCB0305_LED_INDEX_D1_GREEN_LED,
    PCB0305_LED_INDEX_D1_BLUE_LED,
    PCB0305_LED_INDEX_D2_GREEN_LED,
    PCB0305_LED_INDEX_D2_BLUE_LED,
    PCB0305_LED_INDEX_BOS1921A_RED_LED,
    PCB0305_LED_INDEX_BOS1921A_GREEN_LED,
    PCB0305_LED_INDEX_BOS1921A_BLUE_LED,
    PCB0305_LED_INDEX_BOS1921B_RED_LED,
    PCB0305_LED_INDEX_BOS1921B_GREEN_LED,
    PCB0305_LED_INDEX_BOS1921B_BLUE_LED,
    PCB0305_LED_INDEX_D2_RED_LED,
    PCB0305_LED_COUNT
} PCB0305LedIndex;

typedef enum
{
    PCB0305_RGB_LED_D1,
    PCB0305_RGB_LED_D2,
    PCB0305_RGB_LED_BOS1921_SLOT_A,
    PCB0305_RGB_LED_BOS1921_SLOT_B,
    PBC0305_RGB_LED_COUNT
} Pcb0305RgbLedIndex;

bool pcb0305Init();
const Gpio* pcb0305GetGpio(Pcb0305GpioIndex index);
const I2c* pcb0305GetI2c(Pcb0305I2cIndex index);
const Spi* pcb0305GetSpi(Pcb0305SpiIndex index);
const Usb* pcb0305GetUsb(void);
const Led** pcb0305GetLed(PCB0305LedIndex index);
const RgbLed* pcb0305GetRgbLed(Pcb0305RgbLedIndex index);
