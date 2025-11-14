/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/
#pragma once

#include <boreasHalMcu/drivers/button/button.h>
#include <boreasHalMcu/drivers/led/rgbLed.h>
#include <bos-core/driver/bos1921.h>
#include <stdbool.h>

typedef enum
{
    BOS1921_SLOT_A,
    BOS1921_SLOT_B,
    _BOS1921_HANDLE_LENGTH
} HapticDriverEnum;

typedef enum
{
    RGB_LED_BOS1921_SLOT_A,
    RGB_LED_BOS1921_SLOT_B,
    _RGB_LED_LENGTH
} RgbLedEnum;

typedef struct
{
    Bos1921Handle bos1921Handle[_BOS1921_HANDLE_LENGTH];
    Button* userButton;
    const RgbLed* rgbLed[_RGB_LED_LENGTH];
} ApplicationContext;

bool applicationInit(const ApplicationContext* ctx);

void onUserBtnEvent(bool isPressed);

bool applicationBootStrap();
