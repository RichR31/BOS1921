/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "buttonConfig.h"

#include <bos-core/driver/bosDriver.h>
#include <bos-core/hapticButton/hapticButton.h>
#include <stdint.h>

typedef enum
{
    BUTTON_STAGE_RELEASE,
    BUTTON_STAGE_PRESS_0,
    BUTTON_STAGE_PRESS_1
} ButtonStageEnum;

const char* buttonClick =
    "00000007001B003C006900A100E3012C017C01D00226027C02D00320036A03AB03E3041104320446044D0445042D040703D20391034402EE02"
    "91022F01CB0166010400A700510005FFC3FF8FFF68FF50FF49FF4BFF53FF5FFF6EFF81FF96FFABFFC1FFD4FFE5FFF2FFFC0000";

uint32_t buttonClickSamplingRateKHz = 8;

static const DetectionConfig pressSensingConfig = {
    .debounceUs = 1, .threshold = 4200, .type = SENSING_DETECTION_TYPE_THRESHOLD};

static const DetectionConfig releaseSensingConfig =
{.debounceUs = 1, .threshold = 3500, .type = SENSING_DETECTION_TYPE_THRESHOLD};

static const FeedbackConfig feedback60v = {.type = FEEDBACK_CONFIG_TYPE_SLICE,
                                           .sliceFeedback = {.nbrSlice = 2,
                                                             .repeatCycle = 1,
                                                             .samplingRateInKHz = 8,
                                                             .slice = {{.type = SLICE_TYPE_SINE,
                                                                        .nbCycle = 1,
                                                                        .params.sine =
                                                                            {
                                                                                .mvMin = 0,
                                                                                .mvMax = 60000,
                                                                                .frequency = 175,
                                                                            }},
                                                                       {.type = SLICE_TYPE_SINE,
                                                                        .nbCycle = 1,
                                                                        .params.sine = {
                                                                            .mvMin = -10000,
                                                                            .mvMax = 0,
                                                                            .frequency = 500,
                                                                        }}}}};

const HapticButtonConfig automotiveGradeButtonProfile = {.nbOfActions = 2,
                                                         .buttonActions = {{
                                                                               .detectionConfig = pressSensingConfig,
                                                                               .feedbackConfig = feedback60v,
                                                                               .stage = BUTTON_STAGE_RELEASE,
                                                                               .nextStage = BUTTON_STAGE_PRESS_0,
                                                                           },
                                                                           {
                                                                               .detectionConfig = releaseSensingConfig,
                                                                               .feedbackConfig = feedback60v,
                                                                               .stage = BUTTON_STAGE_PRESS_0,
                                                                               .nextStage = BUTTON_STAGE_RELEASE,
                                                                           }},
                                                         .initialStage = BUTTON_STAGE_RELEASE,
                                                         .piezoPressPolarity = BOS_FORCE_POLARITY_NEGATIVE};
