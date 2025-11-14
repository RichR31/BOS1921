/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BosInterruptStruct BosInterrupt;

typedef enum
{
    BOS_INTERRUPT_FEATURE_WAVEFORM_DONE = 0,
    BOS_INTERRUPT_FEATURE_SENSE_COMPARATOR_TRIGGER,
    BOS_INTERRUPT_FEATURE_ERROR_OCCURRED
} BosInterruptFeature;

/**
 * @brief Returns the current interrupt mask.
 *
 * @param[in]   instance    The BosInterrupt instance.
 * @param[in]   mask        The pointer where the interrupt mask value will be stored.
 *
 * @return True if the mask have been read, otherwise false.
 */
typedef bool (*BosInterruptGetMask)(const BosInterrupt* instance, uint16_t* mask);

/**
 * @brief Sets the interrupt mask.
 *
 * @param[in]   instance    The BosInterrupt instance.
 * @param[in]   mask        The mask to apply to the interrupt mask.
 *
 * @return True if the mask have been written, otherwise false.
 */
typedef bool (*BosInterruptSetMask)(const BosInterrupt* instance, uint16_t mask);

/**
 * @brief Sets bits of the interrupt mask.
 *
 * @param[in]   instance    The BosInterrupt instance.
 * @param[in]   mask        The bits mask to apply to the interrupt mask.
 *
 * @return True if the mask have been written, otherwise false.
 */
typedef bool (*BosInterruptSetMaskBits)(const BosInterrupt* instance, uint16_t mask);

/**
 * @brief Clears bits of the interrupt mask.
 *
 * @param[in]   instance    The BosInterrupt instance.
 * @param[in]   mask        The bits mask to apply to the interrupt mask
 *
 * @return True if the mask have been written, otherwise false.
 */
typedef bool (*BosInterruptClearMaskBits)(const BosInterrupt* instance, uint16_t mask);

/**
 * @brief Returns the active interrupt status
 *
 * @param[in]   instance    The BosInterrupt instance.
 * @param[in]   intStatus        The pointer where the active interrupt status will be stored.
 *
 * @return True if the status have been read, otherwise false.
 */
typedef bool (*BosInterruptStatus)(const BosInterrupt* instance, uint16_t* intStatus);

/**
 * @brief Enable the interrupt associated with a specific standard feature.
 *
 * @param[in]   instance    The BosInterrupt instance.
 * @param[in]   feature     The feature we want to enable the interrupt.
 *
 * @return True if the interrupt have been enabled, otherwise false.
 */
typedef bool (*BosInterruptEnableFeature)(const BosInterrupt* instance, BosInterruptFeature feature);

/**
 * @brief Disable the interrupt associated with a specific standard feature.
 *
 * @param[in]   instance    The BosInterrupt instance.
 * @param[in]   feature     The feature we want to disable the interrupt.
 *
 * @return True if the interrupt have been enabled, otherwise false.
 */
typedef bool (*BosInterruptDisableFeature)(const BosInterrupt* instance, BosInterruptFeature feature);

struct BosInterruptStruct
{
    BosInterruptGetMask getMask;
    BosInterruptSetMask setMask;
    BosInterruptSetMaskBits setMaskBits;
    BosInterruptClearMaskBits clearMaskBits;
    BosInterruptStatus getStatus;

    BosInterruptEnableFeature enableFeatureInt;
    BosInterruptDisableFeature disableFeatureInt;
};

#ifdef __cplusplus
}
#endif
