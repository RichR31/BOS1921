/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <boreasHalMcu/drivers/i2c/i2c.h>
#include <boreasHalMcu/drivers/spi/spi.h>
#include <boreasHalMcu/drivers/usb/usb.h>

#include "boreasHalMcu/drivers/led/led.h"

typedef enum
{
    PCB0273_GPIO_INDEX_FLASH_HOLD,
    PCB0273_GPIO_INDEX_IO0,
    PCB0273_GPIO_INDEX_IO1,
    PCB0273_GPIO_INDEX_IO2,
    PCB0273_GPIO_INDEX_IO3,
    PCB0273_GPIO_INDEX_USER_BUTTON,
    PCB0273_GPIO_INDEX_BOS0614_GPIO0,
    PCB0273_GPIO_INDEX_BOS0614_GPIO1,
    PCB0273_GPIO_INDEX_BOS0614_GPIO2,
    PCB0273_GPIO_INDEX_BOS0614_GPIO3,
    PCB0273_GPIO_INDEX_SLEEP,
    PCB0273_GPIO_COUNT
} Pcb0273GpioIndex;

typedef enum
{
    PCB0273_I2C_INDEX_PCA9535_0 = 0,
    PCB0273_I2C_INDEX_BOS0614,
    PCB0273_I2C_COUNT
} Pcb0273I2cIndex;

typedef enum
{
    PCB0273_SPI_INDEX_FLASH = 0,
    PCB0273_SPI_COUNT
} Pcb0273SpiIndex;

typedef enum
{
    LED_INDEX_MCU_1_RED_LED = 0,
    LED_INDEX_MCU_1_GREEN_LED,
    LED_INDEX_MCU_1_BLUE_LED,
    LED_INDEX_MCU_2_RED_LED,
    LED_INDEX_MCU_2_GREEN_LED,
    LED_INDEX_MCU_2_BLUE_LED,
    LED_INDEX_CHANNEL_0_RED_LED,
    LED_INDEX_CHANNEL_0_GREEN_LED,
    LED_INDEX_CHANNEL_0_BLUE_LED,
    LED_INDEX_CHANNEL_1_RED_LED,
    LED_INDEX_CHANNEL_1_GREEN_LED,
    LED_INDEX_CHANNEL_1_BLUE_LED,
    LED_INDEX_CHANNEL_2_RED_LED,
    LED_INDEX_CHANNEL_2_GREEN_LED,
    LED_INDEX_CHANNEL_2_BLUE_LED,
    LED_INDEX_CHANNEL_3_RED_LED,
    LED_INDEX_CHANNEL_3_GREEN_LED,
    LED_INDEX_CHANNEL_3_BLUE_LED,
    PCB0273_LED_COUNT
} Pcb0273LedIndex;

typedef enum
{
    GPIO_TYPE_BOARD = 0,
    GPIO_TYPE_IO_EXPANDER
} GpioType;

bool pcb0273Init();
const Gpio* pcb0273GetGpio(Pcb0273GpioIndex index);
const I2c* pcb0273GetI2c(Pcb0273I2cIndex index);
const Spi* pcb0273GetSpi(Pcb0273SpiIndex index);
const Usb* pcb0273GetUsb(void);
const Led** pcb0273GetLed(Pcb0273LedIndex index);
