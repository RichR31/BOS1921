/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "ioExpander/tca9535/tca9535Driver.h"

#include <assert.h>
#include <string.h>

#include "boreasHalMcu/CMSIS/Driver_Common.h"
#include "boreasUtils/data.h"
#include "ioExpander/gpioIoExpander.h"
#include "ioExpander/ioExpander.h"

#if __has_include("mcuPeripheralDef.h")
#include "mcuPeripheralDef.h"
#endif

#ifndef NBR_IO_EXPENDER_9535

#if defined(NBR_OF_TCA9535)
#define NBR_IO_EXPENDER_9535 NBR_OF_TCA9535
#elif defined(NBR_OF_PCA9535)
#define NBR_IO_EXPENDER_9535 NBR_OF_PCA9535
#else
#define NBR_IO_EXPENDER_9535 0
#endif

#endif


/*************************************************
    Defines
*************************************************/
#define TCA9535_REGISTER_LENGTH_BYTE (1)
#define TCA9535_TOTAL_CH (16)

//***********************************************
//		Registers addresses
//***********************************************

#define TCA9535_ADDRESS_HIGH_REG (1)
#define TCA9535_ADDRESS_LOW_REG (0)

#define TCA9535_ADDRESS_INPUT_0_REG (0x00)
#define TCA9535_ADDRESS_INPUT_1_REG (0x01)
#define TCA9535_ADDRESS_OUTPUT_0_REG (0x02)
#define TCA9535_ADDRESS_OUTPUT_1_REG (0x03)
#define TCA9535_ADDRESS_POL_INV_0_REG (0x04)
#define TCA9535_ADDRESS_POL_INV_1_REG (0x05)
#define TCA9535_ADDRESS_CONFIG_0_REG (0x06)
#define TCA9535_ADDRESS_CONFIG_1_REG (0x07)
#define TCA9535_NBR_OF_REG (0x08)

#define TCA9535_INVALID_REGISTER (0xFF)
#define TCA9535_CONFIG_DEFAULT (0xFF) // GPIOs configured as inputs
#define TCA9535_POLARITY_INV_DEFAULT (0x00) // GPIOs polarity not inverted

#define TCA9535_BANK_CHANNEL_TO_CHANNEL(x)                                                                             \
    ((x < TCA9535_TOTAL_CH / 2) ? (x) : (x - 2)) // From From 0-7 or 10-17 to 0-15
#define TCA9535_BANK_CHANNEL_MAPPING(x) ((x < TCA9535_TOTAL_CH / 2) ? (x) : (x - 10)) // From 0-7 or 10-17 to 0-7
#define TCA9535_IS_BANK_CHANNEL_VALID(x)                                                                               \
    (((0 <= x) && (x < TCA9535_TOTAL_CH / 2)) || (((10 <= x) && (x < (10 + (TCA9535_TOTAL_CH / 2))))) ? (1) : (0))

#define TCA9535_ADDRESS_INPUT_REG(x) ((x == 0) ? (TCA9535_ADDRESS_INPUT_0_REG) : (TCA9535_ADDRESS_INPUT_1_REG))
#define TCA9535_ADDRESS_OUTPUT_REG(x) ((x == 0) ? (TCA9535_ADDRESS_OUTPUT_0_REG) : (TCA9535_ADDRESS_OUTPUT_1_REG))
#define TCA9535_ADDRESS_POL_INV_REG(x) ((x == 0) ? (TCA9535_ADDRESS_POL_INV_0_REG) : (TCA9535_ADDRESS_POL_INV_1_REG))
#define TCA9535_ADDRESS_CONFIG_REG(x) ((x == 0) ? (TCA9535_ADDRESS_CONFIG_0_REG) : (TCA9535_ADDRESS_CONFIG_1_REG))

/*************************************************
    Structures
*************************************************/

/**
 * @note Config and Polarity registers and not read from the device.  Local variables are initialized with default
 *       values as mentioned in datasheets.  Reading registers from a PCA9535 device do not report expected values.
 * @todo Read registers from the device instead of using local variables.
 */
typedef struct
{
    bool init;
    uint8_t i2cAdr;
    const I2c* i2c;
    IoExpanderDriver driver;
    uint8_t configReg[2];
    uint8_t polarityReg[2];
} Context;

static Context driverInstances[NBR_IO_EXPENDER_9535];

/*************************************************
    Forward delcaration Section
*************************************************/
static bool tca9535WriteAllChannels(const IoExpanderDriver* ctx, const uint32_t channels, const GpioState state);
static bool tca9535ReadAllChannels(const IoExpanderDriver* ctx, uint16_t* val);
static bool tca9535WriteChannel(const IoExpanderDriver* ctx, const uint8_t channel, const GpioState state);
static bool tca9535ReadChannel(const IoExpanderDriver* ctx, const uint8_t channel, GpioState* state);
static bool tca9535ConfigureChannelDirection(const IoExpanderDriver* ctx, const uint8_t channel,
                                             const GpioDirection direction);
static bool tca9535ConfigChannelPolarity(const IoExpanderDriver* ctx, const uint8_t channel,
                                         const IoExpenderPolarity polarity);
static bool tca9535Free(const IoExpanderDriver* driver);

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

static bool readReg(Context* ctx, const uint8_t regAdr, uint8_t* reg, uint8_t length)
{
    bool res = ctx->i2c->write(ctx->i2c, ctx->i2cAdr, &regAdr, 1) == ARM_DRIVER_OK;

    res = res && (ctx->i2c->read(ctx->i2c, ctx->i2cAdr, reg, TCA9535_REGISTER_LENGTH_BYTE * length) == ARM_DRIVER_OK);

    return res;
}

static bool writeReg(Context* ctx, const uint8_t regAdr, const uint8_t* reg, const uint8_t length)
{
    uint8_t dataOut[length + 1];

    dataOut[0] = regAdr;

    for (uint8_t index = 0; index < length; index++)
    {
        dataOut[index + 1] = reg[index];
    }

    return ctx->i2c->write(ctx->i2c, ctx->i2cAdr, dataOut, length + 1) == ARM_DRIVER_OK;
}

static bool getChannelRegister(uint8_t channel, uint8_t* reg, uint8_t* normalisedChannel)
{
    if (!TCA9535_IS_BANK_CHANNEL_VALID(channel) || (reg == NULL) || (normalisedChannel == NULL))
    {
        return false;
    }

    if (channel < TCA9535_TOTAL_CH / 2)
    {
        *reg = TCA9535_ADDRESS_LOW_REG;
    }
    else
    {
        *reg = TCA9535_ADDRESS_HIGH_REG;
    }

    *normalisedChannel = TCA9535_BANK_CHANNEL_MAPPING(channel);

    return true;
}

static bool tca9535WriteAllChannels(const IoExpanderDriver* ctx, const uint32_t channels, const GpioState state)
{
    bool res = false;

    if (ctx == NULL || !TCA9535_IS_BANK_CHANNEL_VALID(channels) ||
        (state != GPIO_STATE_LOW && state != GPIO_STATE_HIGH))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t reg[2] = {0, 0};

    // Read 2 sequential registers
    res = readReg(driver, TCA9535_ADDRESS_OUTPUT_0_REG, reg, DATA_ARRAY_LENGTH(reg));

    // TODO to be tested
    if (state == GPIO_STATE_LOW)
    {
        // Clear bits
        for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(reg); index++)
        {
            res = res && (reg[index] &
                          ~((uint8_t)((TCA9535_BANK_CHANNEL_TO_CHANNEL(channels) >> (BYTE_LENGTH_IN_BITS * index)) &
                                      UINT8_MAX)));
        }
    }
    else if (state == GPIO_STATE_HIGH)
    {
        // Set bits
        for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(reg); index++)
        {
            res =
                res &&
                (reg[index] |
                 ((uint8_t)((TCA9535_BANK_CHANNEL_TO_CHANNEL(channels) >> (BYTE_LENGTH_IN_BITS * index)) & UINT8_MAX)));
        }
    }

    // Write 2 sequential registers
    res = res && writeReg(driver, TCA9535_ADDRESS_OUTPUT_0_REG, reg, DATA_ARRAY_LENGTH(reg));

    return res;
}

static bool tca9535ReadAllChannels(const IoExpanderDriver* ctx, uint16_t* val)
{
    if (ctx == NULL || val == NULL)
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t reg[2] = {0, 0};

    bool res = readReg(driver, TCA9535_ADDRESS_INPUT_0_REG, reg, DATA_ARRAY_LENGTH(reg));

    if (res)
    {
        *val = leToH16(reg);
    }

    return res;
}

static bool tca9535WriteChannel(const IoExpanderDriver* ctx, const uint8_t channel, const GpioState state)
{
    if (ctx == NULL || !TCA9535_IS_BANK_CHANNEL_VALID(channel) || (state != GPIO_STATE_HIGH && state != GPIO_STATE_LOW))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint16_t inputLevel = 0;
    uint8_t outputToWrite = 0;
    uint8_t regAdr = 0;
    uint8_t reg = 0;
    uint8_t channelShift = 0;
    uint8_t portState[2];

    // Get the actual state on ports
    bool res = driver->driver.readAllChannels(&driver->driver, &inputLevel);
    hToLe16(inputLevel, portState);

    res = res && getChannelRegister(channel, &reg, &channelShift);

    if (res)
    {
        regAdr = TCA9535_ADDRESS_OUTPUT_REG(reg);
        if (state == GPIO_STATE_HIGH)
        {
            outputToWrite = portState[reg] | ((0x1) << channelShift);
        }
        else if (state == GPIO_STATE_LOW)
        {
            outputToWrite = portState[reg] & (~((0x1) << channelShift));
        }
    }

    // Write a single register
    res = res && writeReg(driver, regAdr, &outputToWrite, sizeof(outputToWrite));

    return res;
}

static bool tca9535ReadChannel(const IoExpanderDriver* ctx, const uint8_t channel, GpioState* state)
{
    if (ctx == NULL || !TCA9535_IS_BANK_CHANNEL_VALID(channel) || (state == NULL))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t data[2] = {0, 0};
    uint8_t reg;
    uint8_t regAdr;
    uint8_t channelShift;
    uint8_t rawRead;

    bool res = getChannelRegister(channel, &reg, &channelShift);
    regAdr = TCA9535_ADDRESS_INPUT_REG(reg);

    res = res && readReg(driver, regAdr, data, sizeof(data));

    // Mask on the ThermometerCoded Channel to read only the required channel
    rawRead = (data[reg] >> channelShift) & MASK_1_BIT;

    if (res)
    {
        if (rawRead == 1)
        {
            *state = GPIO_STATE_HIGH;
        }
        else
        {
            *state = GPIO_STATE_LOW;
        }
    }
    else
    {
        *state = GPIO_STATE_INVALID;
    }


    return res;
}

static bool tca9535ConfigureChannelDirection(const IoExpanderDriver* ctx, const uint8_t channel,
                                             const GpioDirection direction)
{
    if (ctx == NULL || !TCA9535_IS_BANK_CHANNEL_VALID(channel) ||
        (direction != GPIO_DIRECTION_INPUT && direction != GPIO_DIRECTION_OUTPUT))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t regAdr = 0;
    uint8_t channelShift = 0;
    uint8_t dirBit = 0;
    uint8_t reg = 0;

    bool res = getChannelRegister(channel, &reg, &channelShift);
    regAdr = TCA9535_ADDRESS_CONFIG_REG(reg);

    // Configure direction bit
    if (direction == GPIO_DIRECTION_INPUT)
    {
        dirBit = IO_EXPENDER_DIRECTION_INPUT;
    }
    else if (direction == GPIO_DIRECTION_OUTPUT)
    {
        dirBit = IO_EXPENDER_DIRECTION_OUTPUT;
    }

    driver->configReg[reg] &= ~(1 << channelShift);
    driver->configReg[reg] |= ((dirBit & MASK_1_BIT) << channelShift);

    res = res && writeReg(driver, regAdr, &driver->configReg[reg], sizeof(driver->configReg[reg]));

    return res;
}

static bool tca9535ConfigChannelPolarity(const IoExpanderDriver* ctx, const uint8_t channel,
                                         const IoExpenderPolarity polarity)
{
    if (ctx == NULL || !TCA9535_IS_BANK_CHANNEL_VALID(channel))
    {
        return false;
    }

    Context* driver = container_of(ctx, Context, driver);

    uint8_t regAdr = 0;
    uint8_t reg = 0;
    uint8_t channelShift = 0;

    bool res = getChannelRegister(channel, &reg, &channelShift);
    regAdr = TCA9535_ADDRESS_POL_INV_REG(reg);

    driver->polarityReg[reg] &= ~(1 << channelShift);
    driver->polarityReg[reg] |= ((polarity & MASK_1_BIT) << channelShift);

    res = res && writeReg(driver, regAdr, &driver->polarityReg[reg], sizeof(driver->polarityReg[reg]));

    return res;
}

static bool tca9535Free(const IoExpanderDriver* driver)
{
    if (driver == NULL)
    {
        return false;
    }

    Context* ctx = container_of(driver, Context, driver);
    ctx->init = false;

    return true;
}

static bool tca9535RegisterISR(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb, void* arg)
{
    return false;
}

static bool tca9535UnregisterISR(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb)
{
    return false;
}


const IoExpanderDriver tca9535Driver = {
    tca9535WriteAllChannels,
    tca9535ReadAllChannels,
    tca9535WriteChannel,
    tca9535ReadChannel,
    tca9535ConfigureChannelDirection,
    tca9535ConfigChannelPolarity,
    tca9535RegisterISR,
    tca9535UnregisterISR,
    tca9535Free,
};

/*************************************************
    Public Section
*************************************************/

const IoExpanderDriver* tca9535DriverInit(const IoExpanderDriverConf* conf)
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

    memcpy(&ctx->driver, &tca9535Driver, sizeof(tca9535Driver));
    ctx->i2cAdr = conf->addr;
    ctx->i2c = *conf->i2c;

    ctx->configReg[0] = TCA9535_CONFIG_DEFAULT;
    ctx->configReg[1] = TCA9535_CONFIG_DEFAULT;
    ctx->polarityReg[0] = TCA9535_POLARITY_INV_DEFAULT;
    ctx->polarityReg[1] = TCA9535_POLARITY_INV_DEFAULT;

    return &ctx->driver;
}
