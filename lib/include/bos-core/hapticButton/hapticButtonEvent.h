/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "hapticButton.h"

typedef enum
{
    HAPTIC_BUTTON_EVENT_TYPE_STATE_CHANGED_EVENT = 0,
    HAPTIC_BUTTON_EVENT_TYPE_MODE_CHANGED_EVENT,
    HAPTIC_BUTTON_EVENT_TYPE_HAPTIC_START_EVENT,
    HAPTIC_BUTTON_EVENT_TYPE_HAPTIC_END_EVENT,
    HAPTIC_BUTTON_EVENT_TYPE_FREE_EVENT, /**< The button is going to be freed. */
} HapticButtonEventType;

typedef struct
{
    const HapticButton* button;
    HapticButtonState state;
    ButtonStage stage;
    ButtonStage previousStage;
} HapticButtonEvent;

typedef struct
{
    const HapticButton* button;
    HapticButtonMode mode;
} HapticButtonModeChangeEvent;

typedef struct
{
    const HapticButton* button;
} HapticButtonFreeEvent;
