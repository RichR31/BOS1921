/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"

typedef struct _led Led;

typedef enum
{
    LED_STATE_ON,
    LED_STATE_OFF,
    LED_STATE_INVALID
} LedState;

typedef enum
{
    LED_POLARITY_ACTIVE_HIGH,
    LED_POLARITY_ACTIVE_LOW,
} LedPolarity;


/**
 * @brief Get the LED state
 *
 * @param[in] led   Driver Instance
 *
 * @return LEDState The current LED state. If something wrong occurs, the LEDState_Invalid will be returned.
 */
typedef LedState (*LedGet)(const Led* led);

/**
 * @brief Set the LED state
 *
 * @param[in] led   Driver Instance
 * @param[in] state Led State to set
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*LedSet)(const Led* led, const LedState state);

/**
 * @brief Change the LED state to the opposite state ON to Off or Off to On
 *
 * @param[in] led   Driver Instance
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*LedToggle)(const Led* led);

struct _led
{
    LedGet get;
    LedSet set;
    LedToggle toggle;
};

/*
 * @brief Intantiate the LED driver
 *
 * @param[in] Gpio      The gpio driver to use for the LED
 * @param[in] polarity  The gpio state necessary to set for turning on the LED.
 *
 * @return LED The driver instance if the instantiation is successful otherwise NULL
 */
const Led* ledInit(const Gpio* gpio, LedPolarity polarity);
