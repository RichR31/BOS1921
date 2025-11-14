/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>

typedef struct gpioStruct Gpio;

typedef enum
{
    GPIO_STATE_HIGH = 0,
    GPIO_STATE_LOW,
    GPIO_STATE_INVALID
} GpioState;

typedef enum
{
    GPIO_ISR_FALLING = 0,
    GPIO_ISR_RISING,
    GPIO_ISR_BOTH,
    GPIO_ISR_NONE,
} GpioIsr;

typedef enum
{
    GPIO_DIRECTION_INPUT = 0,
    GPIO_DIRECTION_OUTPUT,
} GpioDirection;

typedef void (*GpioIsrCb)(const Gpio* gpio, void* context, GpioIsr event);
typedef bool (*GpioSetDirection)(const Gpio* gpio, GpioDirection direction);
typedef bool (*GpioSet)(const Gpio* gpio, GpioState state);
typedef GpioState (*GpioGet)(const Gpio* gpio);
typedef bool (*GpioRegisterIsr)(const Gpio* gpio, GpioIsr isrMode, GpioIsrCb cb, void* context);
typedef bool (*GpioUnregisterIsr)(const Gpio* gpio);

struct gpioStruct
{
    GpioSetDirection setDirection;
    GpioSet set;
    GpioGet get;
    GpioRegisterIsr registerIsr;
    GpioUnregisterIsr unregisterIsr;
};
