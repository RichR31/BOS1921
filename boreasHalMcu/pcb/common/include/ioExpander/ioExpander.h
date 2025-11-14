/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/drivers/i2c/i2c.h"

typedef enum
{
    IO_EXPENDER_POLARITY_INVERTED = (0x1),
    IO_EXPENDER_POLARITY_NOTINVERTED = (0x0),
} IoExpenderPolarity;

typedef enum
{
    IO_EXPENDER_DIRECTION_INPUT = (0x1),
    IO_EXPENDER_DIRECTION_OUTPUT = (0x0),
} IoExpenderDirection;

typedef struct
{
    uint8_t addr;
    const I2c** i2c;
} IoExpanderDriverConf;


typedef struct _IoExpanderDriver IoExpanderDriver;

/**
 * @brief Write all selected channels at once
 * @param driver Driver context
 * @param channels Channels to write as thermometer coded channels
 * @param state GpioState High or Low
 * @return pass/fail
 */
typedef bool (*IoExpanderWriteAllChannels)(const IoExpanderDriver* driver, uint32_t channels, GpioState on);

/**
 * @brief Read all channels at once. The value is stored in the register structure under INPUT register
 * @param driver Driver context
 * @param val Return value passed as a parameter of all ports on device
 * @return pass/fail
 */
typedef bool (*IoExpanderReadAllChannels)(const IoExpanderDriver* driver, uint16_t* val);

/**
 * @brief Write one channel with desired state
 * @param driver Driver context
 * @param channel Channel as a number (0-7)
 * @param state GpioState High or Low
 * @return pass/fail
 */
typedef bool (*IoExpanderWriteChannel)(const IoExpanderDriver* driver, uint8_t channel, GpioState state);

/**
 * @brief Read specified channel. Value returned by input parameter *state
 * @param driver Driver context
 * @param channel Channel as a number (0-7)
 * @param state State reading for channel (acts as an output value)
 * @return pass/fail
 */
typedef bool (*IoExpanderReadChannel)(const IoExpanderDriver* driver, uint8_t channel, GpioState* state);

/**
 * @brief Read interrupt flag
 * @param[in] driver Driver context
 * @param[out] flag Interrupt flag for channels
 */
typedef bool (*IoExpanderReadInterruptFlag)(const IoExpanderDriver* driver, uint16_t* flag);

/**
 * @brief configure device register according to desired direction of GPIO
 * @param driver Driver context
 * @param channel Channel number
 * @param direction GPIO direction
 * @return pass/fail
 */
typedef bool (*IoExpanderConfigureChannelDirection)(const IoExpanderDriver* driver, uint8_t channel,
                                                    GpioDirection direction);

/**
 * @brief configure device register according to desired direction of GPIO
 * @param driver Driver context
 * @param channel Channel number
 * @param polarity TCA polarity
 * @return pass/fail
 */
typedef bool (*IoExpanderConfigChannelPolarity)(const IoExpanderDriver* driver, uint8_t channel,
                                                IoExpenderPolarity polarity);

/**
 * @brief Un-initialize the driver
 * @param driver pointer
 * @return pass/fail
 */
typedef bool (*IoExpanderFree)(const IoExpanderDriver* driver);

/**
 * @brief Callback function for ISR
 *
 * @param driver Driver context
 * @param arg Argument to be passed to the callback function
 * @param event GpioIsr event
 *
 */
typedef void (*IOExpanderIsrCb)(IoExpanderDriver* driver, void* arg, GpioIsr event);

/*
 * @brief Register ISR for a channel
 *
 * @param driver Driver context
 * @param channel Channel number
 * @param cb ISR Callback function
 * @param arg Argument to be passed to the callback function
 *
 * @return pass/fail
 */
typedef bool (*IoExpanderRegisterISR)(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb, void* arg);


/*
 * @brief Unregister ISR for a channel
 *
 * @param driver Driver context
 * @param channel Channel number
 * @param cb ISR Callback function
 *
 * @return pass/fail
 */
typedef bool (*IoExpanderUnregisterISR)(const IoExpanderDriver* driver, uint8_t channel, IOExpanderIsrCb cb);


struct _IoExpanderDriver
{
    IoExpanderWriteAllChannels writeAllChannels;
    IoExpanderReadAllChannels readAllChannels;
    IoExpanderWriteChannel writeChannel;
    IoExpanderReadChannel readChannel;
    IoExpanderConfigureChannelDirection configChDirection;
    IoExpanderConfigChannelPolarity configChPolarity;
    IoExpanderRegisterISR registerISR;
    IoExpanderUnregisterISR unregisterISR;

    IoExpanderFree free;
};
