/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"

typedef enum
{
    BUTTON_STATE_RELEASE,
    BUTTON_STATE_PRESS,
    BUTTON_STATE_INVALID
} ButtonState;

typedef struct
{
    uint32_t debouncingDelayMs;
    GpioIsr pressIsrType;
} ButtonConfig;

typedef struct _button Button;

typedef void (*ButtonCallback)(const Button* button, void* arg, ButtonState newState);
typedef bool (*ButtonRegisterCallback)(const Button* button, ButtonCallback cb, void* arg);
typedef bool (*ButtonGetCurrentState)(const Button* button, ButtonState* state);

Button* buttonInit(const Gpio* gpio, ButtonConfig* config);

void buttonRoutine(void);

struct _button
{
    ButtonRegisterCallback registerCallback;
    ButtonGetCurrentState getCurrentState;
};
