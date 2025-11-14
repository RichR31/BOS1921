/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "ioExpander/tca9554a/tca9554aDriver.h"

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

#ifndef NBR_OF_TCA9554A
#define NBR_OF_TCA9554A 0
#endif


#define TCA9554A_NBR_CH (8)

/*************************************************
    Register addresses
*************************************************/
#define TCA9554A_ADDRESS_INPUT_REG (0x00)
#define TCA9554A_ADDRESS_OUTPUT_REG (0x01)
#define TCA9554A_ADDRESS_POL_INV_REG (0x02)
#define TCA9554A_ADDRESS_CONFIG_REG (0x03)

/*************************************************
    Structures
*************************************************/

typedef struct
{
    IOExpanderIsrCb cb;
    void* arg;
} IsrContext;

typedef struct
{
    IsrContext isrContext[TCA9554A_NBR_CH];
} IsrHandler;

typedef struct
{
    uint8_t polarity;
    uint8_t input;
} ShadowRegisters;

typedef struct
{
    bool isInit;
    IoExpanderDriver driver;
    IoExpanderDriverConf conf;
    IsrHandler isrHandler;
    ShadowRegisters shadowRegisters;
    const I2c* i2c;
} Context;

static Context instances[NBR_OF_TCA9554A];

/*************************************************
    Private Section
*************************************************/


static Context* getNewInstance()
{
    Context* ctx = NULL;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(instances); index++)
    {
        if (instances[index].isInit == false)
        {
            ctx = &instances[index];
            instances[index].isInit = true;
            break;
        }
    }

    assert(ctx != NULL);
    return ctx;
}

static bool readReg(Context* ctx, const uint8_t regAdr, uint8_t* reg)
{
    bool res = ctx->i2c->write(ctx->i2c, ctx->conf.addr, &regAdr, sizeof(regAdr)) == ARM_DRIVER_OK;

    res = res && (ctx->i2c->read(ctx->i2c, ctx->conf.addr, reg, sizeof(*reg)) == ARM_DRIVER_OK);

    return res;
}

static bool writeReg(Context* ctx, const uint8_t regAdr, const uint8_t reg)
{
    uint8_t dataOut[2] = {regAdr, reg & UINT8_MAX};

    return ctx->i2c->write(ctx->i2c, ctx->conf.addr, dataOut, DATA_ARRAY_LENGTH(dataOut)) == ARM_DRIVER_OK;
}

static bool tca9554aWriteAllChannels(const IoExpanderDriver* ctx, const uint32_t channels, const GpioState state)
{
    if (ctx == NULL || (state != GPIO_STATE_HIGH && state != GPIO_STATE_LOW))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t reg = 0;

    bool res = readReg(driver, TCA9554A_ADDRESS_OUTPUT_REG, &reg);

    if (state == GPIO_STATE_HIGH)
    {
        reg = (uint8_t)channels;
    }
    else if (state == GPIO_STATE_LOW)
    {
        reg = ~((uint8_t)channels);
    }

    res = res && writeReg(driver, TCA9554A_ADDRESS_OUTPUT_REG, reg);

    return res;
}

static bool tca9554aReadAllChannels(const IoExpanderDriver* ctx, uint16_t* val)
{
    if (ctx == NULL || val == NULL)
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    return readReg(driver, TCA9554A_ADDRESS_INPUT_REG, (uint8_t*)val);
}

static bool tca9554aWriteChannel(const IoExpanderDriver* ctx, const uint8_t channel, const GpioState state)
{
    if (ctx == NULL || channel >= TCA9554A_NBR_CH || (state != GPIO_STATE_HIGH && state != GPIO_STATE_LOW))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint16_t inputLevel = 0;
    uint8_t outputToWrite = 0;

    // Get the actual state on ports
    bool res = driver->driver.readAllChannels(&driver->driver, &inputLevel);

    if (state == GPIO_STATE_HIGH)
    {
        outputToWrite = inputLevel | ((0x1) << channel);
    }
    else if (state == GPIO_STATE_LOW)
    {
        outputToWrite = inputLevel & ~((0x1) << channel);
    }

    return res && writeReg(driver, TCA9554A_ADDRESS_OUTPUT_REG, outputToWrite);
}

static bool tca9554aReadChannel(const IoExpanderDriver* ctx, const uint8_t channel, GpioState* state)
{
    if (ctx == NULL || channel >= TCA9554A_NBR_CH || state == NULL)
    {
        return false;
    }
    Context* driver = container_of(ctx, Context, driver);

    uint8_t reg;
    uint8_t rawRead;

    bool res = driver->driver.readAllChannels(&driver->driver, (uint16_t*)&reg);

    if (channel < TCA9554A_NBR_CH && res)
    {
        // Mask on the GreyCoded Channel to read only the required channel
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

static bool tca9554aConfigureChannelDirection(const IoExpanderDriver* ctx, const uint8_t channel,
                                              const GpioDirection direction)
{
    if (ctx == NULL || channel >= TCA9554A_NBR_CH ||
        (direction != GPIO_DIRECTION_INPUT && direction != GPIO_DIRECTION_OUTPUT))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t configReg = 0;

    bool res = readReg(driver, TCA9554A_ADDRESS_CONFIG_REG, &configReg);

    // Configure direction bit
    uint8_t dirBit = 0;
    if (direction == GPIO_DIRECTION_INPUT)
    {
        dirBit = IO_EXPENDER_DIRECTION_INPUT;
    }
    else if (direction == GPIO_DIRECTION_OUTPUT)
    {
        dirBit = IO_EXPENDER_DIRECTION_OUTPUT;
    }

    configReg = configReg & ~(1 << channel);
    configReg = configReg | (dirBit << channel);

    res = res && writeReg(driver, TCA9554A_ADDRESS_CONFIG_REG, configReg);

    return res;
}

static bool tca9554aConfigChannelPolarity(const IoExpanderDriver* ctx, const uint8_t channel,
                                          const IoExpenderPolarity polarity)
{
    if (ctx == NULL || channel >= TCA9554A_NBR_CH)
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t polarityReg;
    bool res = readReg(driver, TCA9554A_ADDRESS_POL_INV_REG, &polarityReg);

    polarityReg &= ~(1 << channel);
    polarityReg |= ((polarity & MASK_1_BIT) << channel);

    res = res && writeReg(driver, TCA9554A_ADDRESS_POL_INV_REG, polarityReg);

    return res;
}

static bool tca9554aRegisterIsr(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb, void* arg)
{
    if (driver == NULL || cb == NULL || channel >= TCA9554A_NBR_CH)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    IsrHandler* isrHandler = &ctx->isrHandler;

    if (isrHandler->isrContext[channel].cb != NULL)
    {
        return false;
    }

    bool res = true;

    if (res)
    {
        isrHandler->isrContext[channel].cb = cb;
        isrHandler->isrContext[channel].arg = arg;
    }

    return res;
}

static bool tca9553aUnregisterIsr(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb)
{
    if (driver == NULL || cb == NULL || channel >= TCA9554A_NBR_CH)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    IsrHandler* isrHandler = &ctx->isrHandler;

    if (isrHandler->isrContext[channel].cb != cb)
    {
        return false;
    }

    isrHandler->isrContext[channel].cb = NULL;
    isrHandler->isrContext[channel].arg = NULL;

    return true;
}

static bool tca9554Free(const IoExpanderDriver* driver)
{
    if (driver == NULL)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    memset(ctx, 0, sizeof(*ctx));

    return true;
}

static void processIsr(Context* ctx)
{
    uint8_t last_input_reg = 0;
    bool res = readReg(ctx, TCA9554A_ADDRESS_INPUT_REG, &last_input_reg);

    if (res)
    {
        if (ctx->shadowRegisters.input != last_input_reg)
        {
            for (uint8_t index = 0; index < TCA9554A_NBR_CH; index++)
            {
                if (ctx->isrHandler.isrContext[index].cb == NULL)
                {
                    continue;
                }

                if ((ctx->shadowRegisters.input & (1 << index)) != (last_input_reg & (1 << index)))
                {
                    GpioIsr event = (last_input_reg & (1 << index)) ? GPIO_ISR_RISING : GPIO_ISR_FALLING;
                    event = ctx->shadowRegisters.polarity & (1 << index)
                                ? (event == GPIO_ISR_RISING ? GPIO_ISR_FALLING : GPIO_ISR_RISING)
                                : event;
                    ctx->isrHandler.isrContext[index].cb(&ctx->driver, ctx->isrHandler.isrContext[index].arg, event);
                }
            }
        }

        ctx->shadowRegisters.input = last_input_reg;
    }
}

const IoExpanderDriver tca9554aDriver = {
    tca9554aWriteAllChannels,
    tca9554aReadAllChannels,
    tca9554aWriteChannel,
    tca9554aReadChannel,
    tca9554aConfigureChannelDirection,
    tca9554aConfigChannelPolarity,
    tca9554aRegisterIsr,
    tca9553aUnregisterIsr,
    tca9554Free,
};

/*************************************************
    Public Section
*************************************************/

IoExpanderDriver* tca9554aDriverInit(const IoExpanderDriverConf* conf)
{
    if (conf == NULL || conf->i2c == NULL || *conf->i2c == NULL || conf->addr == 0)
    {
        assert(false);
        return NULL;
    }

    Context* ctx = getNewInstance();

    if (ctx == NULL)
    {
        return NULL;
    }

    bool res = true;

    ctx->conf = *conf;
    ctx->i2c = *conf->i2c;

    uint8_t last_input_reg = 0;
    res = res && readReg(ctx, TCA9554A_ADDRESS_INPUT_REG, &last_input_reg);

    if (res)
    {
        ctx->shadowRegisters.input = last_input_reg;
    }

    IoExpanderDriver* driver = NULL;

    if (res)
    {
        memcpy(&ctx->driver, &tca9554aDriver, sizeof(tca9554aDriver));
        driver = &ctx->driver;
    }

    return driver;
}

void tca9554aDriverRoutine(void)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(instances); index++)
    {
        if (instances[index].isInit)
        {
            Context* ctx = &instances[index];
            processIsr(ctx);
        }
    }
}
