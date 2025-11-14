/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <boreasHalMcu/drivers/i2c/i2c.h>
#include <boreasHalMcu/drivers/spi/spi.h>
#include <boreasHalMcu/drivers/usb/usb.h>

#include "boreasHalMcu/drivers/button/button.h"
#include "boreasHalMcu/drivers/led/led.h"

typedef enum
{
    PCB0487_GPIO_INDEX_FLASH_HOLD,
    PCB0487_GPIO_INDEX_VDDIO_CONTROL,
    PCB0487_GPIO_INDEX_VBUS_CONTROL,
    PCB0487_GPIO_INDEX_BOS1921A_GPIO,
    PCB0487_GPIO_COUNT
} Pcb0487GpioIndex;


typedef enum
{
    PCB0487_I2C_INDEX_BOS1921A = 0,
    PCB0487_I2C_COUNT
} Pcb0487I2cIndex;

typedef enum
{
    PCB0487_SPI_INDEX_FLASH = 0,
    PCB0487_SPI_COUNT
} Pcb0487SpiIndex;

typedef enum
{
    PCB0487_LED_D1_RED = 0,
    PCB0487_LED_D1_GREEN,
    PCB0487_LED_D1_BLUE,
    PCB0487_LED_D2_RED,
    PCB0487_LED_D2_GREEN,
    PCB0487_LED_D2_BLUE,
    PCB0487_LED_BOS1921A_RED,
    PCB0487_LED_BOS1921A_GREEN,
    PCB0487_LED_BOS1921A_BLUE,
    PCB0487_LED_COUNT
} Pcb0487LedIndex;


bool pcb0487Init(void);
const Gpio* pcb0487GetGpio(Pcb0487GpioIndex index);
const I2c* pcb0487GetI2c(Pcb0487I2cIndex index);
const Spi* pcb0487GetSpi(Pcb0487SpiIndex index);
const Usb* pcb0487GetUsb(void);
const Button* pcb0487GetUserButton(void);
const Led* pcb0487GetLed(Pcb0487LedIndex index);
