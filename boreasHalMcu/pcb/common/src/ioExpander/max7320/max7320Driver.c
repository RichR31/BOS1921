/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "ioExpander/max7320/max7320Driver.h"

#include <assert.h>
#include <string.h>

#include "boreasHalMcu/CMSIS/Driver_Common.h"
#include "boreasUtils/data.h"
#include "ioExpander/gpioIoExpander.h"
#include "ioExpander/ioExpander.h"

#if __has_include("mcuPeripheralDef.h")
#include "mcuPeripheralDef.h"
#endif

/*************************************************
    Defines
*************************************************/

#ifndef NBR_OF_MAX7320
#define NBR_OF_MAX7320 0
#endif

#define MAX7320_TOTAL_CH (8)

// Address decoding masks (depend on AD2 and AD0)
#define MAX7320_GND_ADR (0x58)
#define MAX7320_VCC_ADR (0x5D)

/*************************************************
    Structures
*************************************************/

typedef struct
{
    bool initialized;
    uint8_t i2cAdr;
    const I2c* i2c;
    IoExpanderDriver driver;
} Context;

static Context driverInstances[NBR_OF_MAX7320];

/*************************************************
    Private Section
*************************************************/
static Context* getNewInstance()
{
    Context* ctx = NULL;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(driverInstances); index++)
    {
        if (driverInstances[index].initialized == false)
        {
            ctx = &driverInstances[index];
            driverInstances[index].initialized = true;
            break;
        }
    }

    assert(ctx != NULL);
    return ctx;
}

static bool readReg(Context* ctx, uint8_t* reg)
{
    bool res = (ctx->i2c->read(ctx->i2c, ctx->i2cAdr, reg, sizeof(*reg)) == ARM_DRIVER_OK);

    return res;
}

static bool writeOutput(Context* ctx, const uint8_t reg)
{
    uint8_t dataOut[1] = {reg & UINT8_MAX};

    return ctx->i2c->write(ctx->i2c, ctx->i2cAdr, dataOut, DATA_ARRAY_LENGTH(dataOut)) == ARM_DRIVER_OK;
}

static bool max7320WriteAllChannels(const IoExpanderDriver* ctx, const uint32_t channels, const GpioState state)
{
    bool res = false;

    if (ctx == NULL || (state != GPIO_STATE_LOW && state != GPIO_STATE_HIGH))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t reg = 0;

    res = readReg(driver, &reg);

    if (state == GPIO_STATE_HIGH)
    {
        reg = (uint8_t)channels;
    }
    else if (state == GPIO_STATE_LOW)
    {
        reg = ~((uint8_t)channels);
    }

    res = res && writeOutput(driver, reg);

    return res;
}

static bool max7320ReadAllChannels(const IoExpanderDriver* ctx, uint16_t* val)
{
    if (ctx == NULL || val == NULL)
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    return readReg(driver, (uint8_t*)val);
}

static bool max7320WriteChannel(const IoExpanderDriver* ctx, const uint8_t channel, const GpioState state)
{
    bool res = false;

    if (ctx == NULL || channel >= MAX7320_TOTAL_CH || (state != GPIO_STATE_HIGH && state != GPIO_STATE_LOW))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t inputLevel = 0;
    uint8_t outputToWrite = 0;

    // Get the actual state on ports
    res = driver->driver.readAllChannels(&driver->driver, (uint16_t*)&inputLevel);

    if (state == GPIO_STATE_HIGH)
    {
        outputToWrite = inputLevel | ((0x1) << channel);
    }
    else if (state == GPIO_STATE_LOW)
    {
        outputToWrite = inputLevel & ~((0x1) << channel);
    }

    res = res && writeOutput(driver, outputToWrite);

    return res;
}

static bool max7320ReadChannel(const IoExpanderDriver* ctx, const uint8_t channel, GpioState* state)
{
    if (ctx == NULL || channel >= MAX7320_TOTAL_CH || state == NULL)
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    bool res = false;
    uint8_t reg;
    uint8_t rawRead;

    res = driver->driver.readAllChannels(&driver->driver, (uint16_t*)&reg);

    if (res)
    {
        rawRead = (reg >> channel) & MASK_1_BIT;
        if (rawRead == 1)
        {
            *state = GPIO_STATE_HIGH;
        }
        else
        {
            *state = GPIO_STATE_LOW;
        }
    }

    return res;
}

static bool max7320ConfigureChannelDirection(const IoExpanderDriver* ctx, const uint8_t channel,
                                             const GpioDirection direction)
{
    return true;
}

static bool max7320ConfigChannelPolarity(const IoExpanderDriver* ctx, const uint8_t channel,
                                         const IoExpenderPolarity polarity)
{
    return true;
}

static bool max7320Free(const IoExpanderDriver* driver)
{
    if (driver == NULL)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);

    memset(ctx, 0, sizeof(*ctx));

    return true;
}

static bool max7320RegisterIsr(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb, void* arg)
{
    return false;
}

static bool max7320UnregisterIsr(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb)
{
    return false;
}

static IoExpanderDriver max7320Driver = {
    max7320WriteAllChannels,
    max7320ReadAllChannels,
    max7320WriteChannel,
    max7320ReadChannel,
    max7320ConfigureChannelDirection,
    max7320ConfigChannelPolarity,
    max7320RegisterIsr,
    max7320UnregisterIsr,
    max7320Free,
};

/*************************************************
    Public Section
*************************************************/

const IoExpanderDriver* max7320DriverInit(const IoExpanderDriverConf* conf)
{
    if (conf == NULL || conf->addr == 0 || conf->i2c == NULL || *conf->i2c == NULL)
    {
        assert(false);
        return NULL;
    }

    Context* ctx = getNewInstance();
    assert(ctx != NULL);
    if (ctx == NULL)
    {
        return NULL;
    }

    memcpy(&ctx->driver, &max7320Driver, sizeof(max7320Driver));
    ctx->i2cAdr = conf->addr;
    ctx->i2c = *conf->i2c;

    return &ctx->driver;
}
