/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "boreasHalMcu/drivers/button/button.h"

#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "boreasHalMcu/hal/boreasTime.h"
#include "boreasUtils/data.h"
#include "mcuPeripheralDef.h"

typedef struct
{
    Button button;
    bool isInitiated;
    const Gpio* gpio;
    ButtonConfig config;
    ButtonState state;
    ButtonCallback callback;
    uint32_t timeStamp;
    ButtonState newState;
    void* arg;
} Context;

static Context context[NBR_OF_BUTTON];

static void initFct(Context* ctx);

static Context* getNewContext()
{
    Context* ctx = NULL;

    for (size_t index = 0; index < DATA_ARRAY_LENGTH(context); index++)
    {
        if (context[index].isInitiated == false)
        {
            context[index].isInitiated = true;
            context[index].state = BUTTON_STATE_RELEASE;
            ctx = &context[index];
            break;
        }
    }

    assert(ctx != NULL);

    return ctx;
}

static ButtonState getStateMapping(GpioIsr event, GpioIsr pressISRType)
{
    ButtonState _state;

    if (event == GPIO_ISR_NONE || event == GPIO_ISR_BOTH)
    {
        _state = BUTTON_STATE_INVALID;
    }
    else if (event == pressISRType)
    {
        _state = BUTTON_STATE_PRESS;
    }
    else
    {
        _state = BUTTON_STATE_RELEASE;
    }

    return _state;
}

static void callback(const Gpio* gpio, void* context, GpioIsr event)
{

    (void)gpio;

    if (context != NULL)
    {
        Context* ctx = (Context*)context;

        ButtonState newState = getStateMapping(event, ctx->config.pressIsrType);

        if (ctx->state != newState)
        {
            ctx->timeStamp = timeGet();
            ctx->newState = newState;
        }
    }
}

static void validateNewState(Context* ctx)
{
    if (ctx->state != ctx->newState)
    {
        TimeStamp currentTime = timeGet();
        TimeStamp delta = currentTime - ctx->timeStamp;

        if (delta >= ctx->config.debouncingDelayMs)
        {
            ctx->state = ctx->newState;
            ctx->timeStamp = 0;

            if (ctx->callback != NULL)
            {
                ctx->callback(&ctx->button, ctx->arg, ctx->state);
            }
        }
    }
}

/*
 * Public Section
 */

Button* buttonInit(const Gpio* gpio, ButtonConfig* config)
{
    if (config == NULL || gpio == NULL || config->pressIsrType >= GPIO_ISR_BOTH)
    {
        return NULL;
    }

    Context* ctx = getNewContext();

    if (ctx == NULL)
    {
        return NULL;
    }

    Button* button = NULL;

    ctx->gpio = gpio;

    memcpy(&ctx->config, config, sizeof(*config));

    if (ctx->gpio->registerIsr(ctx->gpio, GPIO_ISR_BOTH, callback, ctx) == true)
    {
        button = &ctx->button;
        initFct(ctx);
    }
    else
    {
        memset(ctx, 0, sizeof(*ctx));
    }

    return button;
}

void buttonRoutine()
{
    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(context); index++)
    {
        if (context[index].isInitiated)
        {
            validateNewState(&context[index]);
        }
    }
}

static bool registerCallback(const Button* button, ButtonCallback cb, void* arg)
{
    bool res = false;

    if (button != NULL)
    {
        Context* ctx = container_of(button, Context, button);

        ctx->callback = cb;
        ctx->arg = arg;
        res = true;
    }

    return res;
}

static bool getCurrentState(const Button* button, ButtonState* state)
{
    bool res = false;

    if (button != NULL && state != NULL)
    {
        Context* ctx = container_of(button, Context, button);

        *state = ctx->state;
        res = true;
    }

    return res;
}

/*
 * Private Section
 */

static void initFct(Context* ctx)
{
    ctx->button.getCurrentState = getCurrentState;
    ctx->button.registerCallback = registerCallback;
}
