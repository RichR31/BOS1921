/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "ioExpander/gpioIoExpander.h"

#include <assert.h>
#include <string.h>

#include "boreasUtils/data.h"
#include "ioExpander/ioExpander.h"

#if __has_include("mcuPeripheralDef.h")
#include "mcuPeripheralDef.h"
#endif

#ifndef NBR_OF_IO_EXPANDER_GPIO
#define NBR_OF_IO_EXPANDER_GPIO 0
#endif

/******************************
 * private section
 *****************************/


typedef struct
{
    bool isInit;
    GpioIoExpanderConf conf;
    const IoExpanderDriver* ioExpanderDriver;
    Gpio driver;
    GpioIsrCb cb;
    void* cbArg;
    GpioIsr isrMode;
} Context;

static Context instances[NBR_OF_IO_EXPANDER_GPIO];

/******************************
 * private section
 *****************************/

static Context* getNewInstance()
{
    Context* ctx = NULL;

    for (uint16_t index = 0; index < DATA_ARRAY_LENGTH(instances); index++)
    {
        if (instances[index].isInit == false)
        {
            ctx = &instances[index];
            instances[index].isInit = true;
            break;
        }
    }

    return ctx;
}

static void interruptCallback(IoExpanderDriver* _driver, void* arg, GpioIsr event)
{
    if (arg == NULL || _driver == NULL)
    {
        return;
    }

    Context* ctx = (Context*)arg;

    if (ctx->isInit && ctx->cb != NULL && ctx->isrMode == event)
    {
        ctx->cb(&ctx->driver, ctx->cbArg, event);
    }
}

static bool gpioIoExpanderWrite(const Gpio* ctx, GpioState state)
{
    bool res = ctx != NULL && state != GPIO_STATE_INVALID;

    Context* driver = container_of(ctx, Context, driver);
    res = res && driver->conf.direction != GPIO_DIRECTION_INPUT;
    res = res && driver->ioExpanderDriver->writeChannel(driver->ioExpanderDriver, driver->conf.channel, state);

    return res;
}

static GpioState gpioIoExpanderRead(const Gpio* ctx)
{
    GpioState state = GPIO_STATE_INVALID;

    bool res = ctx != NULL;
    Context* driver = container_of(ctx, Context, driver);
    res = res && driver->ioExpanderDriver->readChannel(driver->ioExpanderDriver, driver->conf.channel, &state);
    state = res ? state : GPIO_STATE_INVALID;

    return state;
}

static bool gpioIoExpanderRegisterIsr(const Gpio* gpio, GpioIsr isrMode, GpioIsrCb cb, void* arg)
{
    if (gpio == NULL || isrMode == GPIO_ISR_NONE || cb == NULL)
    {
        return false;
    }

    Context* ctx = container_of(gpio, Context, driver);
    bool res = ctx->cb == NULL;

    res = res && ctx->ioExpanderDriver->registerISR(ctx->ioExpanderDriver, ctx->conf.channel, interruptCallback, ctx);

    if (res)
    {
        ctx->cb = cb;
        ctx->cbArg = arg;
        ctx->isrMode = isrMode;
    }

    return res;
}

static bool gpioIoExpanderUnregisterIsr(const Gpio* gpio)
{
    if (gpio == NULL)
    {
        return false;
    };

    Context* ctx = container_of(gpio, Context, driver);

    bool res = ctx->cb != NULL;

    if (res)
    {
        ctx->cb = NULL;
        ctx->cbArg = NULL;
    }

    res = res && ctx->ioExpanderDriver->unregisterISR(ctx->ioExpanderDriver, ctx->conf.channel, interruptCallback);

    return res;
}

static void initiateDriver(Context* ctx)
{
    ctx->driver.set = gpioIoExpanderWrite;
    ctx->driver.get = gpioIoExpanderRead;
    ctx->driver.registerIsr = gpioIoExpanderRegisterIsr;
    ctx->driver.unregisterIsr = gpioIoExpanderUnregisterIsr;
}


/******************************
 * public section
 *****************************/
bool gpioIoExpanderUnInit(const Gpio* gpio)
{
    for (uint16_t index = 0; index < DATA_ARRAY_LENGTH(instances); index++)
    {
        if (instances[index].isInit && (&instances[index].driver) == gpio)
        {
            Context* ctx = &instances[index];
            memset(ctx, 0, sizeof(Context));
            return true;
        }
    }
    return false;
}

const Gpio* gpioIoExpanderInit(const IoExpanderDriver* ioExpanderDriver, const GpioIoExpanderConf* conf)
{
    if (ioExpanderDriver == NULL)
    {
        return NULL;
    }

    Context* ctx = getNewInstance();
    assert(ctx);

    if (ctx == NULL)
    {
        return NULL;
    }

    Gpio* driver = NULL;

    initiateDriver(ctx);
    ctx->ioExpanderDriver = ioExpanderDriver;
    ctx->conf = *conf;

    // Configure direction
    bool res = ctx->ioExpanderDriver->configChDirection(ioExpanderDriver, ctx->conf.channel, ctx->conf.direction);

    if (ctx->conf.direction == GPIO_DIRECTION_OUTPUT)
    {
        res = res && ctx->driver.set(&ctx->driver, ctx->conf.initState);
    }
    else if (ctx->conf.direction == GPIO_DIRECTION_INPUT)
    {
        res = res &&
              ctx->ioExpanderDriver->configChPolarity(ioExpanderDriver, ctx->conf.channel, ctx->conf.interruptPolarity);
    }
    else
    {
        res = false;
    }

    if (res)
    {
        driver = &ctx->driver;
        ctx->isInit = true;
    }

    return driver;
}
