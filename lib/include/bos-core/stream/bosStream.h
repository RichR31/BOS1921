/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A BosStream is a stream of data encoded in PCM16 format read, convert and send to a Boreas IC to generate an haptic
 * feedback. Each stream value is a 16-bit signed integer.
 *
 * The stream values are converted to match the voltage range of the Boreas IC. If the Boreas IC as a voltage range of
 * -95V to +95V, the value 32767 will be converted to +95V and the value -32768 will be converted to -95V. If the Boreas
 * IC as a voltage range of 0V to 60V, the value 32767 will be converted to 60V and the value 0 will be converted to 0V.
 * All negative values will be converted to 0V.
 */

typedef struct BosStreamStruct BosStream;

/**
 * @brief Try to read samples from the stream.
 *
 * @note When a stream is finished, the stream may be rewind to the beginning.
 *
 * @param[in]   stream      Stream instance
 * @param[out]  sampleDst   Destination buffer for the samples
 * @param[in]   dstSize     Number of samples to read
 *
 * @retval -1   Stream is finished.
 * @retval 0    No data available, but stream is not finished.
 * @retval >0   Number of samples read.
 */
typedef int32_t (*BosStreamRead)(const BosStream* stream, int16_t* sampleDst, size_t dstSize);

/**
 * @brief Skip a number of samples in the stream.
 *
 * @param[in]   stream      Pointer to the stream
 * @param[out]  nbSkipped   Number of samples to skip
 */
typedef bool (*BosStreamSkip)(const BosStream* stream, size_t nbSkipped);

/**
 * @brief Rewind the stream to the beginning.
 *
 * @param[in]   stream      Pointer to the stream.
 *
 * @return true if the stream is rewinded, false otherwise.
 */
typedef bool (*BosStreamRewind)(const BosStream* stream);

/**
 * @brief Check if the stream is finished.
 *
 * @param[in]   stream      Pointer to the stream.
 *
 * @return true if the stream is finished.
 */
typedef bool (*BosStreamIsFinished)(const BosStream* stream);

/**
 * @brief Close this stream and free all it related resources.
 *
 * @param[in]   stream      Pointer to the stream.
 */
typedef void (*BosStreamClose)(const BosStream* stream);

struct BosStreamStruct
{
    BosStreamRead read;
    BosStreamSkip skip;
    BosStreamRewind rewind;
    BosStreamIsFinished isFinished;
    BosStreamClose close;
};

#ifdef __cplusplus
}
#endif
