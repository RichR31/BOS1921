/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "boreasHalMcu/drivers/led/led.h"

#include <assert.h>
#include <stdbool.h>

#include "boreasUtils/data.h"
#include "mcuPeripheralDef.h"


typedef struct
{
    bool isInitiated;
    Led led;
    LedPolarity polarity;
    const Gpio* gpio;
} Context;


static Context context[NBR_OF_LED];

/*
 * Private Section
 */

static Context* getNewContext()
{
    Context* ctx = NULL;

    for (size_t index = 0; index < DATA_ARRAY_LENGTH(context); index++)
    {
        if (context[index].isInitiated == false)
        {
            context[index].isInitiated = true;
            ctx = &context[index];
            break;
        }
    }

    assert(ctx != NULL);
    return ctx;
}

static LedState stateFromGpio(Context* ctx, GpioState state)
{
    LedState ledState = LED_STATE_INVALID;

    if (state == GPIO_STATE_HIGH)
    {
        if (ctx->polarity == LED_POLARITY_ACTIVE_LOW)
        {
            ledState = LED_STATE_OFF;
        }
        else if (ctx->polarity == LED_POLARITY_ACTIVE_HIGH)
        {
            ledState = LED_STATE_ON;
        }
        else
        {
            ledState = LED_STATE_INVALID;
        }
    }
    else if (state == GPIO_STATE_LOW)
    {
        if (ctx->polarity == LED_POLARITY_ACTIVE_LOW)
        {
            ledState = LED_STATE_ON;
        }
        else if (ctx->polarity == LED_POLARITY_ACTIVE_HIGH)
        {
            ledState = LED_STATE_OFF;
        }
        else
        {
            ledState = LED_STATE_INVALID;
        }
    }
    else
    {
        ledState = LED_STATE_INVALID;
    }

    return ledState;
}

static GpioState gpioFromState(Context* ctx, LedState state)
{
    GpioState gpioState = GPIO_STATE_INVALID;

    if (state == LED_STATE_ON)
    {
        if (ctx->polarity == LED_POLARITY_ACTIVE_LOW)
        {
            gpioState = GPIO_STATE_LOW;
        }
        else if (ctx->polarity == LED_POLARITY_ACTIVE_HIGH)
        {
            gpioState = GPIO_STATE_HIGH;
        }
        else
        {
            gpioState = GPIO_STATE_INVALID;
        }
    }
    else if (state == LED_STATE_OFF)
    {
        if (ctx->polarity == LED_POLARITY_ACTIVE_LOW)
        {
            gpioState = GPIO_STATE_HIGH;
        }
        else if (ctx->polarity == LED_POLARITY_ACTIVE_HIGH)
        {
            gpioState = GPIO_STATE_LOW;
        }
        else
        {
            gpioState = GPIO_STATE_INVALID;
        }
    }
    else
    {
        gpioState = GPIO_STATE_INVALID;
    }

    return gpioState;
}

/*
 * Public Section
 */

LedState ledRead(const Led* led)
{
    if (led == NULL)
    {
        return LED_STATE_INVALID;
    }

    Context* ctx = container_of(led, Context, led);

    return stateFromGpio(ctx, ctx->gpio->get(ctx->gpio));
}

bool ledWrite(const Led* led, const LedState state)
{
    if (led == NULL)
    {
        return false;
    }

    Context* ctx = container_of(led, Context, led);

    const Gpio* gpio = ctx->gpio;
    GpioState stateToWrite = gpioFromState(ctx, state);

    if (gpio == NULL || stateToWrite == GPIO_STATE_INVALID)
    {
        return false;
    }

    return gpio->set(gpio, stateToWrite);
}

bool ledToggle(const Led* led)
{
    if (led == NULL)
    {
        return false;
    }

    bool res = false;

    if (led->get(led))
    {
        res = led->set(led, LED_STATE_ON);
    }
    else
    {
        res = led->set(led, LED_STATE_OFF);
    }

    return res;
}

const Led* ledInit(const Gpio* gpio, LedPolarity polarity)
{
    if (gpio == NULL)
    {
        return NULL;
    }

    Context* ctx = getNewContext();

    if (ctx == NULL)
    {
        return NULL;
    }

    ctx->gpio = gpio;
    ctx->polarity = polarity;

    ctx->led.set = ledWrite;
    ctx->led.get = ledRead;
    ctx->led.toggle = ledToggle;

    ctx->led.set(&ctx->led, LED_STATE_OFF);

    return &ctx->led;
}
