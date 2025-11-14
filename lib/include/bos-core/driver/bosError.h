/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BosErrorMask uint16_t

typedef enum
{
    BOS_ERROR_NO_ERROR = 0,
    BOS_ERROR_SHORT_CIRCUIT,
    BOS_ERROR_UVLO,
    BOS_ERROR_UVLO12,
    BOS_ERROR_IDAC,
    BOS_ERROR_OVT,
    BOS_ERROR_OVV,
    BOS_ERROR_OVLO12,
    BOS_ERROR_MAX_POWER,
    BOS_ERROR_MAX_ERROR,
    BOS_ERROR_OORV5,
    BOS_ERROR_OPEN_CIRCUIT,
    BOS_ERROR_SENSE_SHORT_CIRCUIT,
    // If you add something here, don't forget to update HapticStudio accordingly (IcErrorNotification)
    BOS_ERROR_LENGTH,
} BosError;

#define BOS_ERROR_REAL_ERROR_MASK ((BosErrorMask)0x027F)

#define BOS_ERROR_TO_MASK(error) (1 << ((error) - 1))

#define BOS_ERROR_SHORT_CIRCUIT_MASK BOS_ERROR_TO_MASK(BOS_ERROR_SHORT_CIRCUIT)
#define BOS_ERROR_UVLO_MASK BOS_ERROR_TO_MASK(BOS_ERROR_UVLO)
#define BOS_ERROR_UVLO12_MASK BOS_ERROR_TO_MASK(BOS_ERROR_UVLO12)
#define BOS_ERROR_IDAC_MASK BOS_ERROR_TO_MASK(BOS_ERROR_IDAC)
#define BOS_ERROR_OVT_MASK BOS_ERROR_TO_MASK(BOS_ERROR_OVT)
#define BOS_ERROR_OVV_MASK BOS_ERROR_TO_MASK(BOS_ERROR_OVV)
#define BOS_ERROR_OVLO12_MASK BOS_ERROR_TO_MASK(BOS_ERROR_OVLO12)
#define BOS_ERROR_OORV5_MASK BOS_ERROR_TO_MASK(BOS_ERROR_OORV5)

// TODO Following "errors" are warning. Need to be removed when the warning system is implemented into the GUI
#define BOS_ERROR_MAX_POWER_MASK BOS_ERROR_TO_MASK(BOS_ERROR_MAX_POWER)
#define BOS_ERROR_MAX_ERROR_MASK BOS_ERROR_TO_MASK(BOS_ERROR_MAX_ERROR)
#define BOS_ERROR_OPEN_CIRCUIT_MASK BOS_ERROR_TO_MASK(BOS_ERROR_OPEN_CIRCUIT)
#define BOS_ERROR_SENSE_SHORT_CIRCUIT_MASK BOS_ERROR_TO_MASK(BOS_ERROR_SENSE_SHORT_CIRCUIT)

/**
 * @brief Convert an BosError array to a BosErrorMask
 *
 * @param[in] errors    The array of errors
 * @param[in] nbErrors  The number of errors in the array
 *
 * @return BosErrorMask
 */

BosErrorMask bosErrorToBosErrorMask(const BosError* errors, uint8_t nbErrors);

/**
 * @brief Convert a BosErrorMask to an array of BosError
 *
 * @param[in] errorMask     The BosErrorMask
 * @param[out] errors        The array of BosError
 * @param[in] maxNbErrors   The maximum number of errors in the array
 *
 * @return The number of errors in the array
 */
uint8_t bosErrorMaskToBosError(BosErrorMask errorMask, BosError* errors, uint8_t maxNbErrors);

#ifdef __cplusplus
}
#endif
