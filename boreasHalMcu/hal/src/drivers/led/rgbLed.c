/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#include "boreasHalMcu/drivers/led/rgbLed.h"

#include <assert.h>
#include <string.h>

#include "boreasUtils/data.h"
#include "mcuPeripheralDef.h"

typedef struct
{
    bool isInitiated;
    RgbLed rgbLed;
    LedPolarity polarity;
    const Gpio* gpio[3]; // rgb
    RgbLedColor color;
    LedState state;
} Context;

static Context context[NBR_OF_RGB_LED];


/*
 * Private Section
 */

static Context* getNewContext()
{
    Context* ctx = NULL;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(context); index++)
    {
        if (context[index].isInitiated == false)
        {
            context[index].isInitiated = true;
            ctx = &context[index];
            break;
        }
    }

    return ctx;
}


static void gpioFromState(Context* ctx, GpioState gpioStates[3])
{
    if (ctx->state == LED_STATE_OFF)
    {
        GpioState gpioState = ctx->polarity == LED_POLARITY_ACTIVE_LOW ? GPIO_STATE_HIGH : GPIO_STATE_LOW;
        for (size_t i = 0; i < DATA_ARRAY_LENGTH(ctx->gpio); i++)
        {
            gpioStates[i] = gpioState;
        }
    }
    else if (ctx->state == LED_STATE_ON)
    {
        GpioState gpioStateOn = ctx->polarity == LED_POLARITY_ACTIVE_LOW ? GPIO_STATE_LOW : GPIO_STATE_HIGH;
        GpioState gpioStateOff = ctx->polarity == LED_POLARITY_ACTIVE_LOW ? GPIO_STATE_HIGH : GPIO_STATE_LOW;
        gpioStates[0] = (ctx->color == RGB_LED_COLOR_RED || ctx->color == RGB_LED_COLOR_MAGENTA ||
                         ctx->color == RGB_LED_COLOR_YELLOW)
                            ? gpioStateOn
                            : gpioStateOff;
        gpioStates[1] = (ctx->color == RGB_LED_COLOR_GREEN || ctx->color == RGB_LED_COLOR_YELLOW ||
                         ctx->color == RGB_LED_COLOR_CYAN)
                            ? gpioStateOn
                            : gpioStateOff;
        gpioStates[2] = (ctx->color == RGB_LED_COLOR_BLUE || ctx->color == RGB_LED_COLOR_CYAN ||
                         ctx->color == RGB_LED_COLOR_MAGENTA)
                            ? gpioStateOn
                            : gpioStateOff;
    }
    else
    {
        for (size_t i = 0; i < DATA_ARRAY_LENGTH(ctx->gpio); i++)
        {
            gpioStates[i] = GPIO_STATE_INVALID;
        }
    }
}

static bool rgbLedSetState(Context* ctx, LedState state)
{
    ctx->state = state;
    GpioState gpioState[3];
    gpioFromState(ctx, gpioState);
    bool res = true;
    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(gpioState); i++)
    {
        if (ctx->gpio[i] != NULL)
        {
            res = ctx->gpio[i]->set(ctx->gpio[i], gpioState[i]) && res;
        }
    }
    return res;
}

static bool rgbLedTurnOn(const RgbLed* rgbLed, RgbLedColor color)
{
    if (rgbLed == NULL)
    {
        return false;
    }
    Context* ctx = container_of(rgbLed, Context, rgbLed);
    ctx->color = color;
    return rgbLedSetState(ctx, LED_STATE_ON);
}

static bool rgbLedTurnOff(const RgbLed* rgbLed)
{
    if (rgbLed == NULL)
    {
        return false;
    }
    Context* ctx = container_of(rgbLed, Context, rgbLed);
    return rgbLedSetState(ctx, LED_STATE_OFF);
}

static bool rgbLedToggle(const RgbLed* rgbLed)
{
    if (rgbLed == NULL)
    {
        return false;
    }
    Context* ctx = container_of(rgbLed, Context, rgbLed);
    LedState newState = ctx->state == LED_STATE_OFF ? LED_STATE_ON : LED_STATE_OFF;
    return rgbLedSetState(ctx, newState);
}

bool rgbLedSetColor(const RgbLed* rgbLed, RgbLedColor color)
{
    if (rgbLed == NULL)
    {
        return false;
    }
    Context* ctx = container_of(rgbLed, Context, rgbLed);
    ctx->color = color;
    return rgbLedSetState(ctx, ctx->state);
}

/*
 * Public Section
 */


const RgbLed* rgbLedInit(const Gpio* red, const Gpio* green, const Gpio* blue, LedPolarity polarity)
{
    if (red == NULL && green == NULL && blue == NULL)
    {
        return NULL;
    }

    Context* ctx = getNewContext();

    assert(ctx != NULL);

    if (ctx == NULL)
    {
        return NULL;
    }

    ctx->gpio[0] = red;
    ctx->gpio[1] = green;
    ctx->gpio[2] = blue;
    ctx->polarity = polarity;
    ctx->color = RGB_LED_COLOR_GREEN;

    ctx->rgbLed.turnOn = rgbLedTurnOn;
    ctx->rgbLed.turnOff = rgbLedTurnOff;
    ctx->rgbLed.toggle = rgbLedToggle;
    ctx->rgbLed.setColor = rgbLedSetColor;

    if (rgbLedSetState(ctx, LED_STATE_OFF))
    {
        return &ctx->rgbLed;
    }
    else
    {
        memset(ctx, 0, sizeof(Context));
        return NULL;
    }
}
