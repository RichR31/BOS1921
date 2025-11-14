/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/bosDef.h>

#include "bos-core/stream/bosStreamFactory.h"

#define HAPTIC_BUTTON_STATE_LIST                                                                                       \
    X(HAPTIC_BUTTON_STATE_PRESSED, "Button Pressed")                                                                   \
    X(HAPTIC_BUTTON_STATE_RELEASED, "Button Released")                                                                 \
    X(HAPTIC_BUTTON_STATE_ACTIVATED, "Button Activated")                                                               \
    X(HAPTIC_BUTTON_STATE_DEACTIVATED, "Button Deactivated")

typedef enum
{
#define X(ENUM, STR) ENUM,
    HAPTIC_BUTTON_STATE_LIST
#undef X
} HapticButtonState;

typedef enum
{
    HAPTIC_BUTTON_MODE_SOFTWARE = 0,
    HAPTIC_BUTTON_MODE_HARDWARE,
    HAPTIC_BUTTON_MODE_HARDWARE_LOW_POWER,
} HapticButtonMode;

static inline const char* hapticButtonStateToString(HapticButtonState state)
{
    const char* value = "";
    switch (state)
    {
#define X(ENUM, STR)                                                                                                   \
    case ENUM:                                                                                                         \
        value = STR;                                                                                                   \
        break;
        HAPTIC_BUTTON_STATE_LIST
#undef X
    }
    return value;
}

typedef uint32_t ButtonId;

typedef uint8_t ButtonStage;

typedef struct ButtonActionStruct ButtonAction;

typedef bool (*CreateApplicativeFeedback)(const HapticButtonState state, BosFeedback* feedback, void* context);
typedef void (*FreeApplicativeFeedback)(BosFeedback* feedback, void* context);

typedef struct
{
    CreateApplicativeFeedback createFeedback;
    FreeApplicativeFeedback freeFeedback;
    void* context;
} ApplicativeFeedback;

typedef enum
{
    FEEDBACK_CONFIG_TYPE_WAVEFORM,
    FEEDBACK_CONFIG_TYPE_SLICE
} FeedbackConfigType;

typedef struct
{
    FeedbackConfigType type;

    union
    {
        BosFeedback bosFeedback;
        SliceFeedback sliceFeedback;
    };
} FeedbackConfig;

struct ButtonActionStruct
{
    DetectionConfig detectionConfig;
    FeedbackConfig feedbackConfig;

    ButtonStage stage;
    ButtonStage nextStage;
};

typedef struct
{
    size_t nbOfActions;
    ButtonAction buttonActions[SENSING_NBR_OF_CONFIG_PER_CHANNEL];
    ButtonStage initialStage;
    BosForcePolarity piezoPressPolarity;
} HapticButtonConfig; // Do not copy this structure directly, use copyHapticButton for this.

typedef struct HapticButtonStruct HapticButton;

/**
 * @brief Callback executed when the state of the haptic button change.
 *
 * @param[in] handle    The haptic button instance.
 * @param[in] context   The haptic button context.
 * @param[in] state     The current button state.
 * @param[in] stage     The current button stage.
 */
typedef void (*HapticButtonCallback)(const HapticButton* handle, void* context, HapticButtonState state,
                                     ButtonStage stage);

/**
 * @brief Retrieve the haptic button configuration.
 *
 * @param[in] handle    The haptic button instance.
 * @param[out] config   The haptic button context.
 *
 * @return True if the operation succeeded and False if the operation failed.
 */
typedef bool (*HapticButtonGetConfig)(const HapticButton* handle, HapticButtonConfig* config);

/**
 * @brief Configure the haptic button.
 *
 * @param[in] handle    The haptic button instance.
 * @param[in] config    The haptic button configuration.
 *
 * @return True if the operation succeeded and False if the operation failed.
 */
typedef bool (*HapticButtonSetConfig)(const HapticButton* handle, const HapticButtonConfig* config);

/**
 * @brief Launch the haptic button.
 *
 * @param[in] handle    The haptic button instance.
 *
 * @return True if the operation succeeded and False if the operation failed.
 */
typedef bool (*HapticButtonEnable)(const HapticButton* handle);

/**
 * @brief Stop the haptic button.
 *
 * @param[in] handle    The haptic button instance.
 *
 * @return True if the operation succeeded and False if the operation failed.
 */
typedef bool (*HapticButtonDisable)(const HapticButton* handle);

/**
 * @brief Stop the haptic button and release resources it used.
 *
 * @param[in] handle    The haptic button instance.
 */
typedef void (*HapticButtonFree)(const HapticButton* handle);

/**
 * @brief Get the force applied to the haptic button.
 *
 * @param[in] handle    The haptic button instance.
 * @param[in] value     The force value.
 *
 * @return True if the operation succeeded and False if the operation failed.
 */
typedef bool (*HapticButtonGetForce)(const HapticButton* handle, int32_t* value);

/**
 * @brief Get the button sensing activation state.
 */
typedef bool (*HapticButtonIsEnabled)(const HapticButton* handle);

/**
 * @brief Get the button haptic activation state.
 */
typedef bool (*HapticButtonIsHapticEnabled)(const HapticButton* handle);

/**
 * @brief Enable haptic feedback of this haptic button.
 *
 * @param[in] handle    The haptic button instance.
 *
 * @return True if the operation succeeded and False if the operation failed.
 */
typedef bool (*HapticButtonHapticEnable)(const HapticButton* handle);

/**
 * @brief Disable haptic feedback of this haptic button.
 *
 * @param[in] handle    The haptic button instance.
 *
 * @return True if the operation succeeded and False if the operation failed.
 */
typedef bool (*HapticButtonHapticDisable)(const HapticButton* handle);


bool hapticButtonGetNbStages(const HapticButton* handle, size_t* nbStages);

struct HapticButtonStruct
{
    HapticButtonGetConfig getConfig;
    HapticButtonSetConfig setConfig;
    HapticButtonEnable enable;
    HapticButtonDisable disable;
    HapticButtonIsEnabled isEnabled;
    HapticButtonHapticEnable hapticEnable;
    HapticButtonHapticDisable hapticDisable;
    HapticButtonIsHapticEnabled isHapticEnabled;
    HapticButtonFree free;
    HapticButtonGetForce getForce;
};
