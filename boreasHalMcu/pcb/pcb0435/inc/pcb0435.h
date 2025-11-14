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

typedef enum
{
    PCB0435_GPIO_INDEX_FLASH_HOLD,
    PCB0435_GPIO_INDEX_USER_BUTTON,
    PCB0435_GPIO_INDEX_VDDIO_CONTROL,
    PCB0435_GPIO_INDEX_VBUS_CONTROL,
    PCB0435_GPIO_INDEX_BOS1921A_GPIO,
    PCB0435_GPIO_COUNT
} Pcb0435GpioIndex;


typedef enum
{
    PCB0435_I2C_INDEX_BOS1921A = 0,
    PCB0435_I2C_COUNT
} Pcb0435I2cIndex;

typedef enum
{
    PCB0435_SPI_INDEX_FLASH = 0,
    PCB0435_SPI_COUNT
} Pcb0435SpiIndex;

typedef enum
{
    PCB0435_LED_INDEX_D1_RED_LED = 0,
    PCB0435_LED_INDEX_D1_GREEN_LED,
    PCB0435_LED_INDEX_D1_BLUE_LED,
    PCB0435_LED_INDEX_D2_RED_LED,
    PCB0435_LED_INDEX_D2_GREEN_LED,
    PCB0435_LED_INDEX_D2_BLUE_LED,
    PCB0435_LED_INDEX_BOS1921A_RED_LED,
    PCB0435_LED_INDEX_BOS1921A_GREEN_LED,
    PCB0435_LED_INDEX_BOS1921A_BLUE_LED,
    PCB0435_LED_COUNT
} Pcb0435LedIndex;

bool pcb0435Init(void);
const Gpio* pcb0435GetGpio(Pcb0435GpioIndex index);
const I2c* pcb0435GetI2c(Pcb0435I2cIndex index);
const Spi* pcb0435GetSpi(Pcb0435SpiIndex index);
const Usb* pcb0435GetUsb(void);
const Led** pcb0435GetLed(Pcb0435LedIndex index);
