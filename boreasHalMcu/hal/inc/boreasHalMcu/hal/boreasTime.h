/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

#define MILLISECOND_IN_NANOSECOND(_ms) ((_ms) * 1000000)
#define NANOSECOND_IN_MILLISECOND(_ns) ((_ns) / 1000000)
#define MICROSECOND_IN_MILLISECOND(_us) ((_us) / 1000)
#define MILLISECOND_IN_MICROSECOND(_ms) ((_ms) * 1000)
#define SECOND_IN_MILLISECOND(_s) ((_s) * 1000)
#define SECOND_IN_MICROSECOND(_s) ((_s) * 1000000)

typedef uint32_t TimeStamp;

/**
 * @brief Wait specific amount time in millisecond.
 *
 * @param[in] timeUs The time in millisecond to wait for
 */
void timeWaitMs(uint32_t timeMs);

/**
 * @brief Wait specific amount time in microsecond.
 *
 * @param[in] timeUs The time in microsecond to wait for
 */
void timeWaitUs(uint32_t timeUs);

/**
 * @brief Get the time since platform has been initiated.
 *
 * @return uint32_t The time in millisecond
 */
TimeStamp timeGet(void);

/**
 * @brief
 *
 * @return
 */
uint64_t timeGetUsCounter(void);

/**
 * @brief with a limited UsCounter, rollover may happen frequently. this function can bypass a single rollover.
 *
 *
 * @return uint64_t delta Time une Us
 */
uint64_t timeGetDeltaUs(uint64_t lastTimeUs, uint64_t currentTimeUs);
