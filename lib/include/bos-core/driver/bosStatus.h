/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "bosError.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    BOS_STATE_IDLE = 0,
    BOS_STATE_CALIBRATION,
    BOS_STATE_RUN,
    BOS_STATE_ERROR,
    BOS_STATE_LENGTH
} BosState;

typedef struct BosStatusStruct BosStatus;

/**
 * @brief Gives the current state of a specific IC.
 *
 * @param[in] instance      The BosStatus instance.
 * @param[out] state        The variable to returns the state value.
 *
 * @return True if the state was successfully retrieved, false otherwise.
 */
typedef bool (*BosStatusGetState)(const BosStatus* instance, BosState* state);

/**
 * @brief Gives the current error mask of a specific IC.
 *
 * @param[in] instance      The BosStatus instance
 * @param[out] errorMask    The variable to returns the error mask value.
 *
 * @return True if the error mask was successfully retrieved, false otherwise.
 */
typedef bool (*BosStatusGetError)(const BosStatus* instance, BosErrorMask* errorMask);

/**
 * @brief Clears the current IC error state.
 *
 * @return True if the error state was successfully cleared, false otherwise.
 */
typedef bool (*BosStatusClearError)(const BosStatus* instance);

struct BosStatusStruct
{
    BosStatusGetState getState;
    BosStatusGetError getError;
    BosStatusClearError clearError;
};

#ifdef __cplusplus
}
#endif
