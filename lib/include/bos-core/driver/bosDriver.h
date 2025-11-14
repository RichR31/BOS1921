/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bosComparator.h"
#include "bosError.h"
#include "bosFifo.h"
#include "bosForce.h"
#include "bosGpio.h"
#include "bosInput.h"
#include "bosInterrupt.h"
#include "bosOutput.h"
#include "bosPower.h"
#include "bosRam.h"
#include "bosStatus.h"


#ifdef __cplusplus
extern "C" {
#endif

#define INVALID_CHIP_ID (UINT16_MAX)

typedef uint16_t ChipId;
typedef uint8_t WaveformId;

typedef struct HapticDriverStruct HapticDriver;

typedef enum
{
    CHIP_REV_A = 0,
    CHIP_REV_B = 1,
    CHIP_REV_C = 2,
    CHIP_REV_D = 3,
    CHIP_REV_E = 4,
    CHIP_REV_F = 5,
    CHIP_REV_G = 6,
    CHIP_REV_UNKNOWN = 255,
} ChipRev;

/*
 * This enum is used between different software then we need to keep fix value overtime for compatibility.
 */
typedef enum
{
    BOS_IC_FAMILY_BOS1211 = 1,
    BOS_IC_FAMILY_BOS0614 = 2,
    BOS_IC_FAMILY_BOS1921 = 3,
    BOS_IC_FAMILY_BOS1221 = 4,
    BOS_IC_FAMILY_BOS1231 = 5,
    BOS_IC_FAMILY_BT017 = 6,
} BosIcFamily;

typedef enum
{
    BOS_IC_MODE_HAPTIC = 0,
    BOS_IC_MODE_SENSING,
} BosIcMode;

typedef enum
{
    BOS_POWER_STATE_SLEEP = 0,
    BOS_POWER_STATE_IDLE = 1,
    BOS_POWER_STATE_ACTIVE = 2,
} BosPowerState;

typedef struct
{
    const uint8_t addr;
    uint16_t value;
} BosRegister;

typedef enum
{
    STABILIZATION_TYPE_CONSTANT_VALUE = 0x00,
    STABILIZATION_TYPE_SINE = 0x01,
    STABILIZATION_TYPE_NONE = 0x02,
    STABILIZATION_TYPE_LENGTH
} StabilizationType;

typedef enum
{
    BOS_SAMPLING_RATE_1024KSPS = 0,
    BOS_SAMPLING_RATE_512KSPS,
    BOS_SAMPLING_RATE_256KSPS,
    BOS_SAMPLING_RATE_128KSPS,
    BOS_SAMPLING_RATE_64KSPS,
    BOS_SAMPLING_RATE_32KSPS,
    BOS_SAMPLING_RATE_16KSPS,
    BOS_SAMPLING_RATE_8KSPS,
} BosSamplingRate;

typedef enum
{
    SENSING_DETECTION_TYPE_THRESHOLD = 0x0,
    SENSING_DETECTION_TYPE_SLOPE = 0x1,
} SensingDetectionType;

typedef enum
{
    BOS_POLARITY_INVALID = 0x00,
    BOS_POLARITY_POSITIVE = 0x01,
    BOS_POLARITY_NEGATIVE = 0x02,
    BOS_POLARITY_BOTH = 0x03,
} BosPolarity;

typedef struct
{
    uint32_t debounceUs;
    int16_t threshold;
    SensingDetectionType type;
} DetectionConfig;

typedef uint8_t ChannelId;

enum
{
    ALL_CHANNELS = 0xFF
};


typedef struct
{
    ChipId chipId;
    ChipRev revisionId;
} BosIcInfo;

static const BosIcInfo INVALID_BOS_IC_INFO = {INVALID_CHIP_ID, CHIP_REV_UNKNOWN};

/**
 * @brief Software Reset the chip
 *
 * @param[in]   device           The haptic driver context
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosReset)(const HapticDriver* device);

/**
 * @brief Return the chip id
 *
 * @param[in]   device         The driver instance
 *
 * @return ChipId Return the chip id
 */
typedef BosIcInfo (*BosGetIcInfo)(const HapticDriver* device);

/**
 * @brief Get the power state of the chip
 *
 * @param[in] device         The driver instance
 * @param[out] state         The power state of the chip
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosGetPowerState)(const HapticDriver* device, BosPowerState* state);

/**
 * @brief Set the power state of the chip
 *
 * @param[in] device           The driver instance
 * @param[in] state            The power state to set
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosSetPowerState)(const HapticDriver* device, BosPowerState state);

/**
 * @brief Get the IC mode
 *
 * @param[in] device         The driver instance
 * @param[out] mode          The IC mode
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosGetIcMode)(const HapticDriver* device, ChannelId channelId, BosIcMode* mode);

/**
 * @brief Set the IC mode
 *
 * @param[in] device         The driver instance
 * @param[in] mode           The IC mode
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosSetIcMode)(const HapticDriver* device, uint8_t channelMask, BosIcMode mode);

/**
 * @brief Reads a register value of a haptic IC.
 *
 * @param[in]   device         The driver instance
 * @param[in] addr      A register address.
 * @param[out] value    A variable pointer to return the register value.
 *
 * @return True if the operation succeed, otherwise false.
 */
typedef bool (*BosGetRegister)(const HapticDriver* device, uint8_t addr, uint16_t* value);

/**
 * @brief Read an array of registers value of a haptic IC.
 *
 * @param[in]   device         The driver instance
 * @param[in] addrArray     An array of register addresses.
 * @param[out] valueArray   A variable pointer to return the registers value.
 * @param[in] nbRegisters   Number of registers in @a addrArray
 *
 * @note addrArray and valueArray must have the same number of entries.
 *
 * @return True if the operation succeed, otherwise false.
 */
typedef bool (*BosGetRegisters)(const HapticDriver* device, const uint8_t* addrArray, uint16_t* valueArray,
                                const size_t nbRegisters);

/**
 * @brief Writes a value into a haptic IC's register.
 *
 * @param[in] device    A haptic driver instance.
 * @param[in] addr      A register address.
 * @param[in] value     A register value to set
 *
 * @return True if the operation succeed, otherwise false.
 */
typedef bool (*BosSetRegister)(const HapticDriver* device, uint8_t addr, uint16_t value);

/**
 * @brief Writes values into haptic IC's registers.
 *
 * @param[in] device        A haptic driver instance.
 * @param[in] addrArray     An array of registers address.
 * @param[in] valueArray    A array of registers value to set.
 * @param[in] nbRegisters   Number of registers into @a addrArray.
 *
 * @note addrArray and valueArray must have the same number of entries.
 *
 * @return True if the operation succeed, otherwise false.
 */
typedef bool (*BosSetRegisters)(const HapticDriver* device, const uint8_t* addrArray, const uint16_t* valueArray,
                                const size_t nbRegisters);

/*
 * @brief Get the number of register available
 */
typedef size_t (*BosGetNumberOfRegister)(void);

/**
 * @brief Activate or deactivate the output
 *
 * @param[in] device           The haptic driver context
 * @param[in] activate      True if activating the output, False if deactivating the output
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosCtrlOutput)(const HapticDriver* device, bool activate);

/**
 * @brief Configure the chip in Fifo mode
 *
 * @param[in] device        The haptic driver instance
 * @param[in] samplingRate  The number of kilo sample per second to play
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosSetFifoMode)(const HapticDriver* device, uint32_t samplingRate, uint8_t outputChannelMask);

/**
 * @brief Activate or deactivate the synchronization mode between chip
 *
 * @param[in] device        The haptic driver instance
 * @param[in] activate      True for activating and False for deactivating
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosSynch)(const HapticDriver* device, bool activate);

/**
 * @brief Referencing the relative int16 value passed in the array to values referencing in the chip domain
 *
 * @param[in]       device      The haptic driver instance
 * @param[in]       dataIn  The relative data point (between INT16_MIN and INT16_MAX)
 * @param[in]       length  The length of the array to reference
 * @param[in]       vMinVolt  The minimum voltage supported by the piezo(s)
 * @param[in]       vMaxVolt  The maximum voltage supported by the piezo(s)
 * @param[out]      dataOut The data converted to the IC reference voltage.
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosReferencingFromRelativeInt16)(const HapticDriver* device, const int16_t* dataIn, size_t length,
                                                int16_t vMinVolt, int16_t vMaxVolt, int16_t* dataOut);

/**
 * @brief Get the error status bits
 *
 * @param[in] device        The haptic driver instance
 * @param[in] errors        Provided error array
 * @param[in] maxLength     Max number of error to copy in the errors array
 *
 * @return The amount of active errors
 */
typedef size_t (*BosGetError)(const HapticDriver* device, BosError* errors, size_t maxLength);

/**
 * @brief Retrieve the BosInput of a specific IC's channel.
 *
 * @param[in] device        The haptic driver instance.
 * @param[in] channel       The channel specific to this IC.
 *
 * @return Pointer to a BosInput or NULL on error.
 */
typedef const BosInput* (*BosGetInput)(const HapticDriver* device, ChannelId channel);

/**
 * @brief Retrieve the BosForce of a specific IC's channel.
 *
 * @param[in] device        The haptic driver instance.
 * @param[in] channel       The channel specific to this IC.
 *
 * @return Pointer to a BosForce or NULL on error.
 */
typedef const BosForce* (*BosGetForce)(const HapticDriver* device, ChannelId channel);

/**
 * @brief Retrieve the BosGpio of a specific IC's channel.
 *
 * @param[in] device        The haptic driver instance.
 * @param[in] channel       The channel specific to this IC.
 *
 * @return Pointer to a BosGpio or NULL if the IC is not having GPIO available.
 */
typedef const BosGpio* (*BosGetGpio)(const HapticDriver* driver, ChannelId channelId);

/**
 * @brief Retrieve the BosInterrupt of a specific IC.
 *
 * @param[in] device        The haptic driver instance.
 *
 * @return Pointer to a BosInterrupt or NULL if the IC don't support interruption.
 */
typedef const BosInterrupt* (*BosGetInterrupt)(const HapticDriver* driver);

/**
 * @brief Retrieve the IC oscillator adjustment step.
 *
 * @param[in] device        The haptic driver instance.
 * @param[in] adjustment    Current oscillator adjustment step.
 *
 * @return True if the operation succeed, otherwise false.
 */
typedef bool (*BosGetOscillatorAdjustment)(const HapticDriver* device, int8_t* adjustment);

/**
 * @brief Set the IC oscillator adjustment step. Increase value to speed-up the oscillator or decrease the value to
 * slow-down the oscillator
 *
 * @param[in] device        The haptic driver instance.
 * @param[in] adjustment    The oscillator adjustment.
 *
 * @return True if the operation succeed, otherwise false.
 */
typedef bool (*BosSetOscillatorAdjustment)(const HapticDriver* device, int8_t adjustment);

/**
 * @brief Retrieve the IC state
 *
 * @param[in] device        The haptic driver instance.
 * @param[in] state         The IC state.
 *
 * @return True if the operation succeed, otherwise false.
 */
typedef bool (*BosGetState)(const HapticDriver* device, BosState* state);

/**
 * @brief Get the BOS's output instance
 *
 * @param[in] device        The haptic driver instance.
 *
 * @return The BOS's output instance
 */
typedef const BosOutput* (*BosGetOutput)(const HapticDriver* device);

/**
 * @brief Retrieve the BosComparator of a specific IC's channel.
 *
 * @param[in] driver        The haptic driver instance.
 * @param[in] channelId     The channel specific to this IC.
 * @param[in] source        The source of the comparator.
 * @param[in] type          The type of the comparator.
 * @param[in] index         The index of the comparator.
 *
 * @return Pointer to a BosComparator or NULL if the IC is not having comparator available.
 */
typedef const BosComparator* (*BosGetComparator)(const HapticDriver* driver, ChannelId channelId,
                                                 BosComparatorSource source, BosComparatorType type, uint8_t index);

/**
 * @brief Get the BOS's RAM instance
 *
 * @param[in] device        The haptic driver instance.
 *
 * @return The BOS's RAM instance
 */
typedef const BosRam* (*BosGetRam)(const HapticDriver* device);

/**
 * @brief Get the BOS's Status instance
 *
 * @param[in] device        The haptic driver instance.
 *
 * @return The BOS's Status instance
 */
typedef const BosStatus* (*BosGetStatus)(const HapticDriver* device);

/**
 * @brief Get the BOS's FIFO instance
 *
 * @param[in] device        The haptic driver instance.
 *
 * @return The BOS's FIFO instance
 */
typedef const BosFifo* (*BosGetFifo)(const HapticDriver* device);

/**
 * @brief Get the BOS's Power control instance
 *
 * @param[in] device        The haptic driver instance.
 *
 * @return The BOS's Power control instance
 */
typedef const BosPower* (*BosGetPower)(const HapticDriver* device);

/**
 * @brief Set the piezo limits for the bos output descriptor
 *
 * @param[in] device        The haptic driver instance
 * @param[in] vMinMilliVolt The minimum voltage in millivolt
 * @param[in] vMaxMilliVolt The maximum voltage in millivolt
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*BosSetPiezoLimits)(const HapticDriver* device, int32_t vMinMilliVolt, int32_t vMaxMilliVolt);

typedef struct
{
    BosPolarity polarity;

    int32_t vMinMilliVolt;
    int32_t vMaxMilliVolt;

    // MicroVolt corresponding to 1 DAC bit
    uint32_t resolutionMicroV;
    // PCM16 millibits corresponding to 1 DAC bit
    uint16_t pcm16ToBosRatio;
    bool isSigned;
} BosOutputDescriptor;

typedef struct
{
    int32_t vMinMilliVolt;
    int32_t vMaxMilliVolt;
    uint32_t resolutionMicroV;
} InputGain;

typedef struct
{
    BosPolarity polarity;
    uint8_t nbGain;
    const InputGain* gainArray;
} BosInputDescriptor;

typedef struct
{
    uint8_t nbrInput;
    uint8_t nbrOutput;

    BosOutputDescriptor out;
    BosInputDescriptor in;
} BosIoDescriptor;

struct HapticDriverStruct
{
    const void* handle;
    BosIcFamily icFamily;
    BosIoDescriptor descriptor;
    BosGetIcInfo getChipId;

    BosGetPowerState getPowerState;
    BosSetPowerState setPowerState;
    BosGetIcMode getMode;
    BosSetIcMode setMode;

    BosReset reset;

    BosGetRegister getRegister;
    BosGetRegisters getRegisters;
    BosSetRegister setRegister;
    BosSetRegisters setRegisters;

    BosSynch synch;

    BosGetNumberOfRegister numberOfRegister;
    BosGetOscillatorAdjustment getOscillatorAdjustment;
    BosSetOscillatorAdjustment setOscillatorAdjustment;

    size_t nbrChannel;

    BosGetInput getInput;
    BosGetForce getForce;
    BosGetGpio getGpio;
    BosGetInterrupt getInterrupt;
    BosGetOutput getOutput;
    BosGetRam getRam;
    BosGetStatus getStatus;
    BosGetFifo getFifo;
    BosGetComparator getComparator;
    BosSetPiezoLimits setPiezoLimits;
};

#ifdef __cplusplus
}
#endif
