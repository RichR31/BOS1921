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

typedef struct BosPowerStruct BosPower;

/**
 * @brief Check if the BOS IC is sleeping.
 *
 * @param instance      The instance of the BOS driver.
 */
typedef bool (*BosPowerIsSleeping)(const BosPower* instance);

/**
 * @brief Put the BOS IC to sleep.
 *
 * @note The sleep level is number associated to a specific sleep mode of the IC.
 * e.g. sleep with retention, sleep without retention, etc.
 *
 * @note The sleep level is IC specific. The available sleep levels are
 * define into the IC specific header file. e.g. bos1921.h, etc
 *
 * @param instance      The instance of the BOS driver.
 * @param sleepLevel    The sleep level to use.
 *
 * @return True if the BOS IC is sleeping, otherwise false.
 */
typedef bool (*BosPowerSleep)(const BosPower* instance, uint8_t sleepLevel);

/**
 * @brief Wake up the BOS IC.
 *
 * @param instance      The instance of the BOS driver.
 *
 * @return True if the BOS IC is awake, otherwise false.
 */
typedef bool (*BosPowerWakeUp)(const BosPower* instance);

struct BosPowerStruct
{
    BosPowerIsSleeping isSleeping;
    BosPowerSleep sleep;
    BosPowerWakeUp wakeUp;
};

#ifdef __cplusplus
}
#endif
