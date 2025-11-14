/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "ioExpander/pca9574/pca9574Driver.h"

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

#define TCA9574_TOTAL_CH (8)

#ifndef NBR_OF_PCA9574
#define NBR_OF_PCA9574 (0)
#endif

/*************************************************
    Register addresses
*************************************************/
#define TCA9574_INPUT_REG (0x00)
#define TCA9574_POLARITY_INVERSION_REG (0x01)
#define TCA9574_BUS_HOLD_REG (0x02)
#define TCA9574_PULL_SELECTION_REG (0x03)
#define TCA9574_CONFIGURATION_REG (0x04)
#define TCA9574_OUTPUT_REG (0x05)
#define TCA9574_INTERRUPT_MASK_REG (0x06)
#define TCA9574_INTERRUPT_STATUS_REG (0x07)
#define TCA9574_NBR_REGISTER (8)

#define BUS_HOLD_DISABLE_PULL (0x01)
#define BUS_HOLD_ENABLE_PULL (0x02)

/*************************************************
    Structures
*************************************************/

typedef struct
{
    bool init;
    uint8_t i2cAdr;
    const I2c* i2c;
    IoExpanderDriver driver;
} Context;

static Context driverInstances[NBR_OF_PCA9574];

/*************************************************
    Private Section
*************************************************/


static Context* getNewInstance()
{
    Context* ctx = NULL;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(driverInstances); index++)
    {
        if (driverInstances[index].init == false)
        {
            ctx = &driverInstances[index];
            driverInstances[index].init = true;
            break;
        }
    }

    assert(ctx != NULL);
    return ctx;
}

static bool readReg(Context* ctx, const uint8_t regAdr, uint8_t* reg)
{
    bool res = ctx->i2c->write(ctx->i2c, ctx->i2cAdr, &regAdr, sizeof(regAdr)) == ARM_DRIVER_OK;

    res = res && (ctx->i2c->read(ctx->i2c, ctx->i2cAdr, reg, sizeof(*reg)) == ARM_DRIVER_OK);

    return res;
}

static bool writeReg(Context* ctx, const uint8_t regAdr, const uint8_t reg)
{
    uint8_t dataOut[2] = {regAdr, reg & UINT8_MAX};

    return ctx->i2c->write(ctx->i2c, ctx->i2cAdr, dataOut, DATA_ARRAY_LENGTH(dataOut)) == ARM_DRIVER_OK;
}

static bool tca9574WriteAllChannels(const IoExpanderDriver* ctx, const uint32_t channels, const GpioState state)
{
    bool res = false;

    if (ctx == NULL || (state != GPIO_STATE_LOW && state != GPIO_STATE_HIGH))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t reg = 0;

    res = readReg(driver, TCA9574_OUTPUT_REG, &reg);

    if (state == GPIO_STATE_HIGH)
    {
        reg = (uint8_t)channels;
    }
    else if (state == GPIO_STATE_LOW)
    {
        reg = ~((uint8_t)channels);
    }

    res = res && writeReg(driver, TCA9574_OUTPUT_REG, reg);

    return res;
}

static bool tca9574ReadAllChannels(const IoExpanderDriver* ctx, uint16_t* val)
{
    if (ctx == NULL || val == NULL)
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    return readReg(driver, TCA9574_INPUT_REG, (uint8_t*)val);
}

static bool tca9574WriteChannel(const IoExpanderDriver* ctx, const uint8_t channel, const GpioState state)
{
    bool res = false;

    if (ctx == NULL || channel >= TCA9574_TOTAL_CH || (state != GPIO_STATE_HIGH && state != GPIO_STATE_LOW))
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

    res = res && writeReg(driver, TCA9574_OUTPUT_REG, outputToWrite);

    return res;
}

static bool tca9574ReadChannel(const IoExpanderDriver* ctx, const uint8_t channel, GpioState* state)
{
    if (ctx == NULL || channel >= TCA9574_TOTAL_CH || state == NULL)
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

static bool tca9574ConfigureChannelDirection(const IoExpanderDriver* ctx, const uint8_t channel,
                                             const GpioDirection direction)
{
    bool res = false;

    if (ctx == NULL || channel >= TCA9574_TOTAL_CH ||
        (direction != GPIO_DIRECTION_INPUT && direction != GPIO_DIRECTION_OUTPUT))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t configReg = 0;

    res = readReg(driver, TCA9574_CONFIGURATION_REG, &configReg);

    uint8_t dirBit = direction == GPIO_DIRECTION_INPUT ? IO_EXPENDER_DIRECTION_INPUT : IO_EXPENDER_DIRECTION_OUTPUT;

    configReg &= ~(1 << channel);
    configReg |= (dirBit << channel);

    res = res && writeReg(driver, TCA9574_CONFIGURATION_REG, configReg);
    return res;
}

static bool tca9574ConfigChannelPolarity(const IoExpanderDriver* ctx, const uint8_t channel,
                                         const IoExpenderPolarity polarity)
{
    if (ctx == NULL || channel >= TCA9574_TOTAL_CH)
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t polarityReg;

    bool res = readReg(driver, TCA9574_POLARITY_INVERSION_REG, &polarityReg);

    polarityReg &= ~(1 << channel);
    polarityReg |= ((polarity & MASK_1_BIT) << channel);

    res = res && writeReg(driver, TCA9574_POLARITY_INVERSION_REG, polarityReg);

    return res;
}

static bool tca9574Free(const IoExpanderDriver* driver)
{
    if (driver == NULL)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);

    memset(ctx, 0, sizeof(*ctx));

    return true;
}

static bool disablePullResistor(Context* ctx)
{
    return writeReg(ctx, TCA9574_BUS_HOLD_REG, BUS_HOLD_DISABLE_PULL);
}

static bool tca9574RegisterIsr(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb, void* arg)
{
    return false;
}

static bool tca9574UnregisterISR(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb)
{
    return false;
}

const IoExpanderDriver pca9574Driver = {
    tca9574WriteAllChannels,
    tca9574ReadAllChannels,
    tca9574WriteChannel,
    tca9574ReadChannel,
    tca9574ConfigureChannelDirection,
    tca9574ConfigChannelPolarity,
    tca9574RegisterIsr,
    tca9574UnregisterISR,
    tca9574Free,
};

/*************************************************
    Public Section
*************************************************/

const IoExpanderDriver* pca9574DriverInit(const IoExpanderDriverConf* conf)
{
    if (conf == NULL || conf->addr == 0 || conf->i2c == NULL || *(conf->i2c) == NULL)
    {
        assert(false);
        return NULL;
    }

    Context* ctx = getNewInstance();

    if (ctx == NULL)
    {
        return NULL;
    }

    memcpy(&ctx->driver, &pca9574Driver, sizeof(pca9574Driver));
    ctx->i2cAdr = conf->addr;
    ctx->i2c = *conf->i2c;

    if (!disablePullResistor(ctx))
    {
        memset(ctx, 0, sizeof(*ctx));
        return NULL;
    }

    return &ctx->driver;
}
