/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    MCU_RESET_CAUSE_UNKNOWN = 0,
    MCU_RESET_CAUSE_LOW_POWER,
    MCU_RESET_CAUSE_WATCHDOG,
    MCU_RESET_CAUSE_SOFTWARE,
    MCU_RESET_CAUSE_POR,
    MCU_RESET_CAUSE_EXTERNAL_PIN,
    MCU_RESET_CAUSE_BROWNOUT,
} McuResetCause;

/**
 * Returns the reset cause of the last boot-up.
 * @return Reset cause of the last boot-up.
 */
McuResetCause halMcuGetResetCause();

/**
 * Returns a string that description reset cause of the last boot-up.
 * @param resetCause reset cause of the last boot-up
 *
 * @return A text representation of the last reset cause.
 */
const char* halMcuGetResetCauseName(McuResetCause resetCause);

/**
 * Initializes the watchdog with a specific reset period in milliseconds.
 * @param waitPeriodInMs The reset period in milliseconds.
 *
 * @return true if the watchdog was initialized successfully, false otherwise.
 */
bool halMcuWatchdogInit(uint32_t waitPeriodInMs);

/**
 * Reloads the watchdog counter.
 */
void halMcuWatchDogReload();

/**
 * Reboots the MCU.
 */
void halMcuReboot();


/**
 * Jumps in ROM, if a ROM program is available.
 */
void halMcuJumpInRom();

/**
 * Enters into a specific MCU low power mode.
 *
 * @note If the MCU enters in sleep mode, this function will not return until
 * the MCU wakes up.
 *
 * The sleepLevel is a MCU specific parameter. The available sleep levels are
 * define into the MCU specific header file. e.g. mcuStm32g0.h, mcuStm32f0.h, etc.
 *
 * @param sleepLevel MCU sleep mode to use
 */
void halMcuSleep(uint8_t sleepLevel);

void ASM_NOP();

void ASM_BKPT();

void task_enter_critical(void);

void task_exit_critical(void);
