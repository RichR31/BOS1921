/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/led/led.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/drivers/spi/spi.h"
#include "boreasHalMcu/drivers/usb/usb.h"

typedef enum
{
    PCB0187_GPIO_INDEX_FLASH_HOLD,
    PCB0187_GPIO_INDEX_IO0,
    PCB0187_GPIO_INDEX_IO1,
    PCB0187_GPIO_INDEX_IO2,
    PCB0187_GPIO_INDEX_IO3,
    PCB0187_GPIO_INDEX_USER_BUTTON,
    PCB0187_GPIO_INDEX_BOS1211_GPIO0,
    PCB0187_GPIO_INDEX_BOS1211_GPIO1,
    PCB0187_GPIO_INDEX_BOS1211_GPIO2,
    PCB0187_GPIO_INDEX_BOS1211_GPIO3,
    PCB0187_GPIO_COUNT
} Pcb0187GpioIndex;

typedef enum
{
    PCB0187_SPI_INDEX_BOS1211_IC_0 = 0,
    PCB0187_SPI_INDEX_BOS1211_IC_1,
    PCB0187_SPI_INDEX_BOS1211_IC_2,
    PCB0187_SPI_INDEX_BOS1211_IC_3,
    PCB0187_SPI_INDEX_FLASH,
    PCB0187_SPI_COUNT
} Pcb0187SpiIndex;

typedef enum
{
    LED_INDEX_MCU_1_RED_LED = 0,
    LED_INDEX_MCU_1_GREEN_LED,
    LED_INDEX_MCU_1_BLUE_LED,
    LED_INDEX_MCU_2_GREEN_LED,
    LED_INDEX_MCU_2_BLUE_LED,
    LED_INDEX_MCU_2_RED_LED,
    LED_INDEX_IC_RED_LED,
    LED_INDEX_IC_GREEN_LED,
    LED_INDEX_IC_BLUE_LED,
    PCB0187_LED_COUNT
} Pcb0187LedIndex;

bool pcb0187Init();
const Gpio* pcb0187GetGpio(Pcb0187GpioIndex index);
const Spi* pcb0187GetSpi(Pcb0187SpiIndex index);
const Usb* pcb0187GetUsb(void);
const Led** pcb0187GetLed(Pcb0187LedIndex index);
