/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>
#include <string.h>

#include "boreasHalMcu/CMSIS/Driver_Common.h"
#include "boreasUtils/data.h"
#include "ioExpander/max7320/max7320Driver.h"

#if __has_include("mcuPeripheralDef.h")
#include "mcuPeripheralDef.h"
#endif

/*************************************************
    Defines
*************************************************/

#ifndef NBR_OF_MAX7321
#define NBR_OF_MAX7321 0
#endif

#define MAX7321_TOTAL_CH (8)
#define GPIO_OD_INPUT (GPIO_STATE_HIGH)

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

static Context driverInstances[NBR_OF_MAX7321];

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

static bool readAll(Context* ctx, uint8_t* array, size_t arraySize)
{
    return ctx->i2c->read(ctx->i2c, ctx->i2cAdr, array, arraySize) == ARM_DRIVER_OK;
}

static bool readIoPort(Context* ctx, uint8_t* reg)
{
    return readAll(ctx, reg, 1);
}

static bool writeOutput(Context* ctx, const uint8_t reg)
{
    return ctx->i2c->write(ctx->i2c, ctx->i2cAdr, &reg, 1) == ARM_DRIVER_OK;
}

static bool max7321WriteAllChannels(const IoExpanderDriver* driver, const uint32_t channels, const GpioState state)
{
    if (driver == NULL || channels >= MAX7321_TOTAL_CH || state == GPIO_STATE_INVALID)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    uint8_t reg = 0;

    if (state == GPIO_STATE_HIGH)
    {
        reg = (uint8_t)channels;
    }
    else if (state == GPIO_STATE_LOW)
    {
        reg = ~((uint8_t)channels);
    }

    return writeOutput(ctx, reg);
}

static bool max7321ReadAllChannels(const IoExpanderDriver* driver, uint16_t* val)
{
    if (driver == NULL || val == NULL)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    uint8_t stateRegister = 0;
    bool res = readIoPort(ctx, &stateRegister);
    *val = (uint16_t)stateRegister;

    return res;
}

static bool max7321WriteChannel(const IoExpanderDriver* driver, const uint8_t channel, const GpioState state)
{
    if (driver == NULL || channel >= MAX7321_TOTAL_CH || state == GPIO_STATE_INVALID)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    uint8_t max7321Reg = 0;
    bool res = ctx->driver.readAllChannels(&ctx->driver, (uint16_t*)&max7321Reg);

    if (state == GPIO_STATE_HIGH)
    {
        max7321Reg |= (0x1) << channel;
    }
    else if (state == GPIO_STATE_LOW)
    {
        max7321Reg &= ~((0x1) << channel);
    }

    res = res && writeOutput(ctx, (uint8_t)(max7321Reg));

    return res;
}

static bool max7321ReadChannel(const IoExpanderDriver* driver, const uint8_t channel, GpioState* state)
{
    if (driver == NULL || channel >= MAX7321_TOTAL_CH || state == NULL)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    uint8_t reg;

    if (ctx->driver.readAllChannels(&ctx->driver, (uint16_t*)&reg))
    {
        reg = (reg >> channel) & MASK_1_BIT;
        *state = reg ? GPIO_STATE_HIGH : GPIO_STATE_LOW;
        return true;
    }
    return false;
}

static bool max7321ConfigureChannelDirection(const IoExpanderDriver* driver, const uint8_t channel,
                                             const GpioDirection direction)
{
    if (driver == NULL || channel >= MAX7321_TOTAL_CH ||
        (direction != GPIO_DIRECTION_INPUT && direction != GPIO_DIRECTION_OUTPUT))
    {
        return false;
    }

    if (direction == GPIO_DIRECTION_INPUT)
    {
        return max7321WriteChannel(driver, channel, GPIO_OD_INPUT);
    }
    return false;
}

static bool max7321ConfigChannelPolarity(const IoExpanderDriver* ctx, const uint8_t channel,
                                         const IoExpenderPolarity polarity)
{
    // Not configurable. Will always trig on either edge
    return true;
}

static bool max7321Free(const IoExpanderDriver* driver)
{
    if (driver == NULL)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    memset(ctx, 0, sizeof(*ctx));

    return true;
}

static bool resetInterrupt(const IoExpanderDriver* ctx)
{
    // Reading anything resets the interrupt if triggered
    uint16_t regVal = 0;
    return max7321ReadAllChannels(ctx, &regVal);
}

static bool max7321RegisterIsr(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb, void* arg)
{
    return false;
}

static bool max7321UnregisterIsr(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb)
{
    return false;
}

const IoExpanderDriver ioExpanderDriver = {
    max7321WriteAllChannels,
    max7321ReadAllChannels,
    max7321WriteChannel,
    max7321ReadChannel,
    max7321ConfigureChannelDirection,
    max7321ConfigChannelPolarity,
    max7321RegisterIsr,
    max7321UnregisterIsr,
    max7321Free,
};

/*************************************************
    Public Section
*************************************************/
bool max7321DriverUnInit(const IoExpanderDriver* driver)
{
    for (size_t index = 0; index < DATA_ARRAY_LENGTH(driverInstances); index++)
    {
        if (driverInstances[index].initialized && (&driverInstances[index].driver) == driver)
        {
            memset(&driverInstances[index], 0, sizeof(Context));
            return true;
        }
    }
    return false;
}

const IoExpanderDriver* max7321DriverInit(const IoExpanderDriverConf* conf)
{
    if (conf == NULL || conf->addr == 0 || conf->i2c == NULL || *(conf->i2c) == NULL)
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

    memcpy(&ctx->driver, &ioExpanderDriver, sizeof(ioExpanderDriver));
    ctx->i2cAdr = conf->addr;
    ctx->i2c = *conf->i2c;

    if (!resetInterrupt(&ctx->driver))
    {
        memset(ctx, 0, sizeof(*ctx));
        return NULL;
    }

    return &ctx->driver;
}
