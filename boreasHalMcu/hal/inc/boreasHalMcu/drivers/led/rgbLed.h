/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include "led.h"

typedef enum
{
    RGB_LED_COLOR_RED,
    RGB_LED_COLOR_GREEN,
    RGB_LED_COLOR_BLUE,
    RGB_LED_COLOR_YELLOW,
    RGB_LED_COLOR_CYAN,
    RGB_LED_COLOR_MAGENTA,
} RgbLedColor;

typedef struct RgbLedStruct RgbLed;

typedef bool (*RgbLedTurnOn)(const RgbLed* rgbLed, RgbLedColor color);
typedef bool (*RgbLedTurnOff)(const RgbLed* rgbLed);
typedef bool (*RgbLedToggle)(const RgbLed* rgbLed);
typedef bool (*RgbLedSetColor)(const RgbLed* rgbLed, RgbLedColor color);

const RgbLed* rgbLedInit(const Gpio* red, const Gpio* green, const Gpio* blue, LedPolarity polarity);

struct RgbLedStruct
{
    RgbLedTurnOn turnOn;
    RgbLedTurnOff turnOff;
    RgbLedToggle toggle;
    RgbLedSetColor setColor;
};
