/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bos1921.h>

/**
 * @brief Add a Boréas Haptic Driver to a specific slot Id
 *
 * @param[in] driver The Boréas Haptic Driver instance
 * @param[in] slotId The slot id mapped to the Boréas Haptic Driver
 *
 * @return True if the driver is successfully added to the slot id, false otherwise
 */
bool slotCardAddHapticDrivers(const Bos1921Handle* driver, uint8_t slotId);

/**
 * @brief Get the Haptic Driver related to a specific slot Id
 *
 * @param[in] slotId The slot id mapped to the Boréas Haptic Driver
 *
 * @return Not null if a valid driver is mapped with the specified slot id.Null if no driver is instantiated
 */
const Bos1921Handle* slotCardGetHapticDriverBySlotId(uint8_t slotId);


/**
 * @brief Get the slotId from an Haptic Driver instance
 *
 * @param[in] driver The Haptic Driver instance
 * @param[out] slotId The slot id mapped to the Boréas Haptic Driver
 *
 * @return True if the slot id is found, false otherwise
 */
bool slotCardGetSlotIdFromHapticDriver(const Bos1921Handle* driver, uint8_t* slotId);


/**
 *
 * @return Get the amount of Boréas Haptic Driver instantiated(Can less than the theoretically number if
 * the board can support swappable IC)
 */
size_t slotCardGetNbrOfHapticDriverInstance();

/**
 *
 * @return Get the theoretically number of Boréas Haptic Driver that board support package can handle
 */
size_t slotCardGetNbrOfHapticDriverSupported();


/**
 * @brief Get all active Haptic Drivers
 *
 * @param[out] drivers The array of Haptic Drivers
 * @param[out] nbrDrivers The maximum number of Haptic Drivers to copy
 *
 * @return True if the operation succeed, false otherwise
 */
size_t slotCardGetAllActiveHapticDrivers(const Bos1921Handle** drivers, size_t nbrDrivers);
