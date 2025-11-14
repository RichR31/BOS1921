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

typedef struct BosComparatorStruct BosComparator;

typedef enum
{
    BOS_COMPARATOR_SOURCE_INPUT = 0,
    BOS_COMPARATOR_SOURCE_FORCE,
    BOS_COMPARATOR_SOURCE_INVALID,
    BOS_COMPARATOR_SOURCE_LENGTH
} BosComparatorSource;

typedef enum
{
    BOS_COMPARATOR_COMPARE_MODE_ABOVE_THRESHOLD = 0,
    BOS_COMPARATOR_COMPARE_MODE_BELOW_THRESHOLD
} BosComparatorCompareMode;

typedef enum
{
    BOS_COMPARATOR_TYPE_THRESHOLD_HARD = 0,
    BOS_COMPARATOR_TYPE_SLOPE_HARD,
    BOS_COMPARATOR_TYPE_THRESHOLD_SOFT = 0,
    BOS_COMPARATOR_TYPE_LENGTH
} BosComparatorType;

typedef struct
{
    int32_t threshold; // uV for threshold, V/s for slope
    uint32_t debouncingInMicroSec;
    BosComparatorCompareMode compareMode;
} BosComparatorConfig;

typedef enum
{
    BOS_COMPARATOR_EVENT_ID_THRESHOLD_REACHED,
} BosComparatorEventId;

typedef struct
{
    BosHandle handle;
    BosComparatorSource source;
    BosComparatorType type;
    uint8_t id;
    uint8_t channelId;
} BosComparatorEventData;

/**
 * @brief Get the source of the date usef by the comparator.
 *
 * @param[in]   instance    The BosComparator instance.
 *
 * @return The source of the date usef by the comparator.
 */
typedef BosComparatorSource (*BosComparatorGetSource)(const BosComparator* instance);

/**
 * @brief Configure the comparator.
 *
 * @param[in]   instance    The BosComparator instance.
 * @param[out]  config      The comparator configuration to apply.
 *
 * @return True if the comparator have been configured, otherwise false.
 */
typedef bool (*BosComparatorConfigure)(const BosComparator* instance, const BosComparatorConfig* config);

/**
 * @brief Enable the input comparator.
 *
 * @note When the input comparator is enabled, the associated input is not automatically enabled. The BosInput API needs
 * to be used to enable the flow of data to the comparator.
 *
 * @note When the input comparator is enabled, the associated input will automatically be set to the appropriate
 * polarity to match the polarity of the comparator threshold value.
 *
 * @note
 *
 * @param[in]   instance    The BosComparator instance.
 *
 * @return True if the comparator have been enabled, otherwise false.
 */
typedef bool (*BosComparatorEnable)(const BosComparator* instance);

/**
 * @brief Disable the input comparator.
 *
 * @note When the input comparator is disabled, the associated input is not automatically disable. The BosInput API
 * needs to be used to disable the flow of data.
 *
 * @note When the input comparator is disable, the associated input will remains polarity to match the polarity of the
 * comparator threshold value.
 *
 * @param[in]   instance    The BosComparator instance.
 *
 * @return True if the comparator have been disabled, otherwise false.
 */
typedef bool (*BosComparatorDisable)(const BosComparator* instance);

/**
 * @brief Returns the current comparator activation state.
 *
 * @param[in]   instance    The BosComparator instance.
 * @param[out]  isEnabled   The current state of the comparator.
 *
 * @return True if the read operation succeed, false otherwise.
 */
typedef bool (*BosComparatorIsEnabled)(const BosComparator* instance, bool* isEnabled);

/**
 * @brief Returns if the comparator threshold have been reached.
 *
 * @note The interrupt flag is available to receive asynchronous notification when comparator threshold is reached.
 *  - The IC GPIO needs to be configured in interrupt (@see bosGpio.h).
 *  - The appropriate interrupt flag needs to be sets (@see bosInterrupt.h).
 *  - A callback function needs to be registered to the eventBus to listen to event group BOS_IC_INPUT (@see eventBus.h
 *
 * @note To clear this reached state the comparator needs to be disabled.
 *
 * @param[in]   instance    The BosComparator instance.
 *
 * @return True if the comparator threshold have been reached, otherwise false.
 */
typedef bool (*BosComparatorIsThresholdsReached)(const BosComparator* instance);

struct BosComparatorStruct
{
    BosComparatorGetSource getSource;
    BosComparatorConfigure configure;
    BosComparatorEnable enable;
    BosComparatorDisable disable;
    BosComparatorIsEnabled isEnabled;
    BosComparatorIsThresholdsReached isThresholdsReached;
};

#ifdef __cplusplus
}
#endif
