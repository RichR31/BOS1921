/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    BOS_INPUT_POLARITY_ERROR = -1,
    BOS_INPUT_POLARITY_POSITIVE = 0,
    BOS_INPUT_POLARITY_NEGATIVE = 1
} BosInputPolarity;

typedef struct BosInputStruct BosInput;

/**
 * @brief Calibrate the BosInput instance
 *
 * @param instance The BosInput instance
 *
 * @return True if the calibration succeeded, false otherwise
 */
typedef bool (*BosInputCalibrate)(const BosInput* instance);

/**
 * @brief Enable the BOS ic input.
 *
 * @param instance  The BOS input instance
 *
 * @return True if the operation succeeded, false if not
 */
typedef bool (*BosInputEnable)(const BosInput* instance);

/**
 * @brief Disable the the BOS ic input
 *
 * @param instance  The BOS input instance
 *
 * @return True if the operation succeeded, false if not
 */
typedef bool (*BosInputDisable)(const BosInput* instance);

/**
 * @brief Returns the current state of the BOS ic input.
 *
 * @param instance  The BOS input instance
 *
 * @return True if the BOS input is enabled, otherwise false.
 */
typedef bool (*BosInputIsEnabled)(const BosInput* instance);

/**
 * @brief Set the sensing polarity of the BOS input (useful for unidirectional sensing IC like the BOS1901)
 *
 * @param instance  The BOS input instance
 * @param polarity  The desired input polarity
 *
 * @return True if the operation succeeded, false if not
 */
typedef bool (*BosInputSetPolarity)(const BosInput* instance, BosInputPolarity polarity);

/**
 * @brief Try to fetch a new value from the input.
 *
 * @param instance  The BOS input instance
 * @param value     The returned value
 *
 * @return True if the fetcher succeed, false otherwise.
 */
typedef bool (*BosInputRead)(const BosInput* instance, int32_t* value);

/**
 * @brief Set the sensitivity of the BosInput.
 *
 * @param[in] instance      The haptic driver instance.
 * @param[in] gain          The BosInput gain.
 *
 * @return True if the operation succeed, false otherwise.
 */
typedef bool (*BosInputSetGain)(const BosInput* instance, uint8_t gain);

/**
 *  @brief Get the sensitivity of the BosInput.
 *
 * @param[in] instance      The haptic driver instance.
 * @param[out] gain         The BosInput gain.
 *
 * @return True if the operation succeed, false otherwise.
 */
typedef bool (*BosInputGetGain)(const BosInput* instance, uint8_t* gain);

struct BosInputStruct
{
    BosInputCalibrate calibrate;
    BosInputEnable enable;
    BosInputDisable disable;
    BosInputIsEnabled isEnabled;
    BosInputSetPolarity setPolarity;
    BosInputRead read;
    BosInputSetGain setGain;
    BosInputGetGain getGain;
};

#ifdef __cplusplus
}
#endif
