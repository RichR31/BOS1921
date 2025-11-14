/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bosHandle.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BosForceStruct BosForce;

typedef enum
{
    BOS_FORCE_POLARITY_POSITIVE = 0,
    BOS_FORCE_POLARITY_NEGATIVE
} BosForcePolarity;

typedef enum
{
    BOS_FORCE_EVENT_ID_RESET,
    BOS_FORCE_EVENT_ID_ACTIVATE,
    BOS_FORCE_EVENT_ID_DEACTIVATE
} BosForceEventId;

typedef struct
{
    BosHandle handle;
    uint8_t index;
} BosForceEventData;

/**
 * @brief Set the polarity of the BOS IC force sensing.
 */
typedef bool (*BosForceSetPolarity)(const BosForce* instance, BosForcePolarity polarity);

/**
 *
 */
typedef bool (*BosForceCalibrate)(const BosForce* instance);

/**
 * @brief Enable the BOS IC force sensing.
 *
 * @param instance  The BOS force instance
 *
 * @return True if the operation succeeded, false if not
 */
typedef bool (*BosForceEnable)(const BosForce* instance);

/**
 * @brief Disable the the BOS IC force sensing
 *
 * @param instance  The BOS force instance
 *
 * @return True if the operation succeeded, false if not
 */
typedef bool (*BosForceDisable)(const BosForce* instance);

/**
 * @brief Returns the current state of the BOS IC force sensing.
 *
 * @param instance  The BOS force instance
 *
 * @return True if the BOS force is enabled, otherwise false.
 */
typedef bool (*BosForceIsEnabled)(const BosForce* instance);

/**
 * @brief Try to fetch a new value from the input.
 *
 * @param instance  The BOS force instance
 * @param value     The value fetched from the input
 *
 * @return True if the fetcher succeed, false otherwise.
 */
typedef bool (*BosForceRead)(const BosForce* instance, int32_t* value);

/**
 * @brief Fetch the current force slope.
 *
 * @param instance  The BOS force instance
 * @param value     The slope of value fetched from the input
 *
 * @return True if the fetcher succeed, false otherwise.
 */
typedef bool (*BosForceSlopeRead)(const BosForce* instance, int32_t* value);

/**
 * @brief Reset the BOS IC force sensing.
 *
 * @param instance  The BOS force instance
 *
 * @return True if the operation succeeded, false if not
 */
typedef bool (*BosForceReset)(const BosForce* instance);

/**
 * @brief Set the polarity of the BOS IC force sensing.
 */
typedef bool (*BosForceSetPolarity)(const BosForce* instance, BosForcePolarity polarity);

struct BosForceStruct
{
    BosForceSetPolarity setPolarity;
    BosForceCalibrate calibrate;
    BosForceEnable enable;
    BosForceDisable disable;
    BosForceIsEnabled isEnabled;
    BosForceRead read;
    BosForceSlopeRead slopeRead;
    BosForceReset reset;
};

#ifdef __cplusplus
}
#endif
