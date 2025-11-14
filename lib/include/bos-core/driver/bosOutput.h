/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/bosDef.h>
#include <bos-core/stream/bosStream.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BosOutputStruct BosOutput;

typedef enum
{
    FEEDBACK_TYPE_PLAYBACK = 0x0,
    FEEDBACK_TYPE_SYNTHESIZER = 0x1,
    FEEDBACK_TYPE_FIFO = 0x2,
    FEEDBACK_TYPE_LENGTH = 0x3,
} FeedbackType;

typedef struct
{
    const BosStream* stream;
    bool isContinuous;
} FifoCtrl;

typedef struct
{
    size_t len;
    uint16_t data[RAM_CTRL_STATIC_BUFFER_SIZE];
} RamCtrl;

typedef union
{
    RamCtrl ramCtrl;
    FifoCtrl fifoCtrl;
} FeedbackCtrl;

typedef struct
{
    uint32_t samplingRateKHz;
    FeedbackType type;
    FeedbackCtrl feedbackCtrl;
} BosFeedback;

typedef struct
{
    bool rpt;
    uint16_t startAddress;
    uint16_t endAddress;
    uint16_t repeatStartAddress;
} RamPlaybackCmdPayload;

typedef bool (*BosOutputArm)(const BosOutput* output, const BosFeedback* feedback);
typedef bool (*BosOutputTrigger)(const BosOutput* output, uint8_t channelMask);

typedef bool (*BosOutputPlay)(const BosOutput* output, const BosFeedback* feedback, uint8_t channelMask);
typedef bool (*BosOutputStop)(const BosOutput* output);

struct BosOutputStruct
{
    BosOutputArm arm;
    BosOutputTrigger trigger;

    BosOutputPlay play;
    BosOutputStop stop;
};

#ifdef __cplusplus
}
#endif
