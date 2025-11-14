/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasHalMcu/drivers/gpio/gpio.h>
#include <boreasHalMcu/drivers/i2c/i2c.h>
#include <boreasHalMcu/drivers/i3c/i3c.h>
#include <boreasUtils/dataWriter.h>
#include <bos-core/bosDef.h>
#include <bos-core/driver/bosDriver.h>
#include <bos-core/driver/bosOutput.h>

#include "bos1921Register.h"

#ifndef BOS1921_RAM_SIZE_WORD
#define BOS1921_RAM_SIZE_WORD (1024)
#endif

#ifndef BOS1921_BUFFER_NB_SAMPLES
#define BOS1921_BUFFER_NB_SAMPLES (BOS1921_RAM_SIZE_WORD)
#endif

#define BOS1921_SLEEP_LEVEL_WITH_RETENTION (0)
#define BOS1921_SLEEP_LEVEL_WITHOUT_RETENTION (1)

#define BOS1921_NBR_OF_CHANNEL (1)
#define BOS1921_I2C_BASE_ADDRESS (0x40)


typedef enum
{
    BOS1921_FORCE_MODE_SENSE_DATA = 0x0,
    BOS1921_FORCE_MODE_ABSOLUTE_FORCE = 0x1,
} Bos1921ForceMode;

typedef const void* Bos1921Handle;

/**
 * @brief Create and initialize a BOS1921 driver instance using I3C.
 *
 * @param[in] port      The I3C port to use for the driver.
 * @param[in] gpio      The GPIO driver initialized in output mode.
 *
 * @return A BOS1921 driver instance, or NULL if initialization failed.
 */
Bos1921Handle bos1921DriverI3cInit(const I3cTarget* port, const Gpio* gpio);

/**
 * @brief Create and initialize a BOS1921 driver instance using I2C.
 *
 * @param[in] port      The I2C port to use for the driver.
 * @param[in] address   The I2C address of the BOS1921.
 * @param[in] gpio      The GPIO driver used for the interrupt pin.
 *
 * @return A BOS1921 driver instance, or NULL if initialization failed.
 */
Bos1921Handle bos1921DriverI2cInit(const I2c* port, uint8_t address, const Gpio* gpio);

/**
 * @brief Destroy a BOS1921 driver instance.
 *
 * @param handle    The BOS1921 driver instance to destroy.
 *
 * @return True if the driver was destroyed successfully, false otherwise.
 */
bool bos1921DriverDestroy(Bos1921Handle handle);

/**
 * @brief Process internal routines of the BOS1921 driver.
 */
void bos1921Routine(void);

/**
 * @brief Set the sleep level of the BOS1921 device.
 *
 * @param handle        The BOS1921 driver instance.
 * @param sleepLevel    The sleep level to set (see BOS1921_SLEEP_LEVEL_* macros).
 */
void bos1921SetSleepLevel(Bos1921Handle handle, uint8_t sleepLevel);

/**
 * @brief Encode a slice block for RAM synthesis.
 *
 * @param writer            The data writer context to write the encoded slice to.
 * @param amplitudeMv       Amplitude in millivolts.
 * @param frequencyMilliHz  Frequency in millihertz.
 * @param cycles            Number of cycles.
 * @param cont              Continuous flag.
 * @param mode              Synthesis mode.
 * @param hcycle            Half cycle flag.
 * @param p180              Phase 180 flag.
 * @param shapeUp           Shape up parameter.
 * @param shapeDown         Shape down parameter.
 *
 * @return True if the slice was successfully encoded, false otherwise.
 */
bool bos1921EncodeSlice(DataWriterCtx* writer, uint32_t amplitudeMv, uint32_t frequencyMilliHz, uint8_t cycles,
                        bool cont, Bos1921SynthSliceMode mode, bool hcycle, bool p180, Bos1921ShapeUpDown shapeUp,
                        Bos1921ShapeUpDown shapeDown);

/**
 * @brief Encode a RAM playback command payload.
 *
 * @param writer            The data writer context to write the encoded payload to.
 * @param ramPlaybackCmd    The RAM playback command parameters.
 *
 * @return True if the payload was successfully encoded, false otherwise.
 */
bool bos1921EncodeRamPlaybackCmdPayload(DataWriterCtx* writer, const RamPlaybackCmdPayload* ramPlaybackCmd);

/**
 * @brief Encode the payload of the RAM synthesis command.
 *
 * @param writer        The data writer context to write the encoded payload to.
 * @param startWave     Start wave index.
 * @param endWave       End wave index.
 * @param stop          Stop flag.
 * @param nxtwv         Next wave flag.
 * @param nxtsl         Next slice flag.
 * @param rpt           Repeat flag.
 * @param reloff        Relative offset flag.
 *
 * @return True if the payload was successfully encoded, false otherwise.
 */
bool bos1921EncodeRamSynthesisPayload(DataWriterCtx* writer, uint8_t startWave, uint8_t endWave, bool stop, bool nxtwv,
                                      bool nxtsl, bool rpt, bool reloff);

/**
 * @brief Encode a wave block for RAM synthesis.
 *
 * @param writer                The data writer context to write the encoded wave block to.
 * @param sliceStartAddress     Starting address of the first slice.
 * @param sliceEndAddress       Ending address of the last slice.
 * @param count                 Number of slices.
 *
 * @return True if the wave block was successfully encoded, false otherwise.
 */
bool bos1921EncodeWaveBlocks(DataWriterCtx* writer, uint16_t sliceStartAddress, uint16_t sliceEndAddress,
                             uint16_t count);

/**
 * @brief Enable or disable open circuit detection in sensing mode.
 *
 * @note Open circuit detection works only in absolute force sensing mode.
 *
 * @param handle    BOS1921 driver instance.
 * @param toEnable  True to enable, false to disable.
 */
void bos1921SetOpenCircuitDetection(Bos1921Handle handle, bool toEnable);

/**
 * Set the short circuit sensing detection.
 *
 * @param handle    BOS1921 driver instance
 * @param toEnable  Enable or disable the short circuit sensing detection.
 */
void bos1921SetShortCircuitSensingDetection(Bos1921Handle handle, bool toEnable);

/**
 * @brief Set the leakage ceiling in force mode.
 *
 * @param handle            BOS1921 driver instance.
 * @param ceilingInMicroV   Leakage ceiling in microvolts.
 *
 * @return True if the operation succeeded, false otherwise.
 */
bool bos1921ForceSetLeakageCeilingInForceMode(Bos1921Handle handle, int32_t ceilingInMicroV);


/**
 * @brief Get the IO descriptor for the BOS1921 device.
 *
 * @return A pointer to the IO descriptor structure.
 */
const BosIoDescriptor* bos1921GetIoDescriptor(void);

/**
 * @brief Get IC information for the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return A structure containing IC information.
 */
BosIcInfo bos1921GetIcInfo(Bos1921Handle handle);

/**
 * @brief Get the power state of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param state     Pointer to store the current power state.
 *
 * @return True if the power state was retrieved successfully, false otherwise.
 */
bool bos1921GetPowerState(Bos1921Handle handle, BosPowerState* state);

/**
 * @brief Set the power state of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param state     Power state to set.
 *
 * @return True if the power state was set successfully, false otherwise.
 */
bool bos1921SetPowerState(Bos1921Handle handle, BosPowerState state);

/**
 * @brief Get the IC mode of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param mode      Pointer to store the current IC mode.
 *
 * @return True if the IC mode was retrieved successfully, false otherwise.
 */
bool bos1921GetIcMode(Bos1921Handle handle, BosIcMode* mode);

/**
 * @brief Set the IC mode of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param mode      IC mode to set.
 *
 * @return True if the IC mode was set successfully, false otherwise.
 */
bool bos1921SetIcMode(Bos1921Handle handle, BosIcMode mode);

/**
 * @brief Reset the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if the device was reset successfully, false otherwise.
 */
bool bos1921Reset(Bos1921Handle handle);

/**
 * @brief Read a register from the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param addr      Register address.
 * @param value     Pointer to store the register value.
 *
 * @return True if the register was read successfully, false otherwise.
 */
bool bos1921GetRegister(Bos1921Handle handle, uint8_t addr, uint16_t* value);

/**
 * @brief Read multiple registers from the BOS1921 device.
 *
 * @param handle        BOS1921 driver instance.
 * @param addrArray     Array of register addresses.
 * @param valueArray    Array to store register values.
 * @param nbRegisters   Number of registers to read.
 *
 * @return True if the registers were read successfully, false otherwise.
 */
bool bos1921GetRegisters(Bos1921Handle handle, const uint8_t* addrArray, uint16_t* valueArray,
                         const size_t nbRegisters);

/**
 * @brief Write a value to a register of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param addr      Register address.
 * @param value     Value to write.
 *
 * @return True if the register was written successfully, false otherwise.
 */
bool bos1921SetRegister(Bos1921Handle handle, uint8_t addr, uint16_t value);

/**
 * @brief Write values to multiple registers of the BOS1921 device.
 *
 * @param handle        BOS1921 driver instance.
 * @param addrArray     Array of register addresses.
 * @param valueArray    Array of values to write.
 * @param nbRegisters   Number of registers to write.
 *
 * @return True if the registers were written successfully, false otherwise.
 */
bool bos1921SetRegisters(Bos1921Handle handle, const uint8_t* addrArray, const uint16_t* valueArray,
                         const size_t nbRegisters);

/**
 * @brief Set the synchronization state of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param activate  True to activate synchronization, false to deactivate.
 *
 * @return True if the operation succeeded, false otherwise.
 */
bool bos1921SetSync(Bos1921Handle handle, const bool activate);

/**
 * @brief Get the number of registers available on the BOS1921 device.
 *
 * @return The number of registers.
 */
size_t bos1921NbrOfRegister(void);

/**
 * @brief Get the oscillator adjustment value.
 *
 * @param handle        BOS1921 driver instance.
 * @param adjustment    Pointer to store the adjustment value.
 *
 * @return True if the adjustment value was retrieved successfully, false otherwise.
 */
bool bos1921GetOscillatorAdjustment(Bos1921Handle handle, int8_t* adjustment);

/**
 * @brief Set the oscillator adjustment value.
 *
 * @param handle        BOS1921 driver instance.
 * @param adjustment    Adjustment value to set.
 *
 * @return True if the adjustment value was set successfully, false otherwise.
 */
bool bos1921SetOscillatorAdjustment(Bos1921Handle handle, int8_t adjustment);

/**
 * @brief Set the piezo voltage limits.
 *
 * @param handle        BOS1921 driver instance.
 * @param vMaxMilliVolt Maximum voltage in millivolts.
 * @param vMinMilliVolt Minimum voltage in millivolts.
 *
 * @return True if the limits were set successfully, false otherwise.
 */
bool bos1921SetPiezoLimits(Bos1921Handle handle, int32_t vMaxMilliVolt, int32_t vMinMilliVolt);

/**
 * @brief Get the IO descriptor with piezo limits for the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return A pointer to the IO descriptor structure.
 */
const BosIoDescriptor* bos1921GetIoDescriptoWithPiezoLimits(Bos1921Handle handle);

/**
 * @brief Activate energy absorption on FIFO to prevent miss handling of the H-bridge on sensing exit
 * @note: Jira Ticket BT015-281. Affected product : BOS1921-REVA and BOS1921-REVB
 */
bool bos1921EnergyAbsorptionEnable(Bos1921Handle handle);

/**
 * @brief Deactivate energy absorption on FIFO to prevent miss handling of the H-bridge on sensing exit
 * @note: Jira Ticket BT015-281. Affected product : BOS1921-REVA and BOS1921-REVB
 */
bool bos1921EnergyAbsorptionDisable(Bos1921Handle handle);

/**
 *Set the force sensing algorithm mode i.e. voltage sensing or absolute force sensing (force summation using bridge
 *flipping feature).
 * @param driver    BOS1921 driver instance
 * @param mode   The desired force mode to set.
 * @return True if the operation succeed, otherwise false.
 */
bool bos1921ForceSetForceMode(Bos1921Handle handle, Bos1921ForceMode mode);

/**
 * Set the saturation activation. This feature is exclusive to the absolute force sensing mode. This set a floor where
 * only positive force is evaluated.
 *
 * @param driver    BOS1921 driver instance
 * @param isEnabled True to enable saturation, false to disable it.
 *
 * @return True if the operation succeed, otherwise false.
 */
bool bos1921ForceSetSaturationActivation(Bos1921Handle handle, bool isEnabled);

/**
 * Set current value of absolute force sensing
 *
 * @note This function is particularly useful when press/release is not done using the the absolute force sensing
 * method.
 * @note One can set the previous threshold to make sure the algo start at the current force applied by the user.
 *
 * @param handle
 * @param desiredCurrentForceInMicroBits    Enabling/disabling
 *
 * @return True if the operation succeed, otherwise false.
 */
bool bos1921AbsoluteForceSetCurrentValue(Bos1921Handle handle, int64_t desiredCurrentForceInMicroBits);

/**
 * Enable the IC leakage compensation mechanism.
 *
 * @param driver    BOS1921 driver instance
 *
 * @return True if the operation succeed, otherwise false.
 */
bool bos1921LeakageCompensationEnable(Bos1921Handle handle);

/**
 * Disable the IC leakage compensation mechanism.
 *
 * @param driver    BOS1921 driver instance
 *
 * @return True if the operation succeed, otherwise false.
 */
bool bos1921LeakageCompensationDisable(Bos1921Handle handle);
