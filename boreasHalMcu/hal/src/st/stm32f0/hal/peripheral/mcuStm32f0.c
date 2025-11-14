/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "mcuStm32f0.h"

#include <stdbool.h>
#include <stm32f0xx_hal_cortex.h>
#include <stm32f0xx_hal_iwdg.h>

#include "boreasHalMcu/hal/halMcu.h"
#include "boreasUtils/data.h"

#define IWDG_MAX_PRESCALE (256)
#define IWDG_MIN_PRESCALE (4)
#define IWDG_INTERNAL_CLK (LSI_VALUE)
#define IWDG_MAX_RELOAD_VALUE (IWDG_RLR_RL)

static IWDG_HandleTypeDef hiwdg;

void halMcuReboot(void)
{
    HAL_NVIC_SystemReset();
}

#define SYSMEM_ADDRESS (uint32_t)0x1FFFC800
typedef void (*pFunction)(void);

void halMcuWatchDogReload(void)
{
    HAL_IWDG_Refresh(&hiwdg);
}

static uint32_t timeToReloadValue(uint32_t waitPeriodInMs)
{
    return (waitPeriodInMs * IWDG_INTERNAL_CLK) / MILLI_PER_UNITY;
}

static bool getWatchdogConfig(uint32_t waitPeriodInMs, uint32_t* prescaler, uint32_t* reload)
{
    bool found = false;

    uint16_t prescalerDivider = IWDG_MIN_PRESCALE;
    uint32_t totalWatchdogValue = timeToReloadValue(waitPeriodInMs);
    uint32_t reloadValue = totalWatchdogValue / prescalerDivider;

    for (uint16_t prescalerValue = 0; prescalerValue < IWDG_MAX_PRESCALE; prescalerValue++)
    {
        if (reloadValue < IWDG_MAX_RELOAD_VALUE)
        {
            *prescaler = prescalerValue;
            *reload = reloadValue;
            found = true;
            break;
        }

        prescalerDivider *= 2;
        reloadValue = totalWatchdogValue / prescalerDivider;
    }

    return found;
}

bool halMcuWatchdogInit(uint32_t waitPeriodInMs)
{
    bool res = getWatchdogConfig(waitPeriodInMs, &hiwdg.Init.Prescaler, &hiwdg.Init.Reload);

    if (!res)
    {
        return false;
    }

    hiwdg.Instance = IWDG;
    hiwdg.Init.Window = IWDG_WINDOW_DISABLE;

    HAL_IWDG_Init(&hiwdg);
    HAL_IWDG_Start(&hiwdg);

    return true;
}

McuResetCause halMcuGetResetCause(void)
{
    McuResetCause reset_cause;

    if (__HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST))
    {
        reset_cause = MCU_RESET_CAUSE_LOW_POWER;
    }
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST) || __HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST))
    {
        reset_cause = MCU_RESET_CAUSE_WATCHDOG;
    }
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST))
    {
        // This reset is induced by calling the ARM CMSIS
        // `NVIC_SystemReset()` function!
        reset_cause = MCU_RESET_CAUSE_SOFTWARE;
    }
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_PORRST))
    {
        reset_cause = MCU_RESET_CAUSE_POR;
    }
    else if (__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST))
    {
        reset_cause = MCU_RESET_CAUSE_EXTERNAL_PIN;
    }
    else
    {
        reset_cause = MCU_RESET_CAUSE_UNKNOWN;
    }

    // Clear all the reset flags or else they will remain set during future
    // resets until system power is fully removed.
    __HAL_RCC_CLEAR_RESET_FLAGS();

    return reset_cause;
}

const char* halMcuGetResetCauseName(McuResetCause reset_cause)
{
    const char* reset_cause_name = "TBD";

    switch (reset_cause)
    {
        case MCU_RESET_CAUSE_UNKNOWN:
            reset_cause_name = "UNKNOWN";
            break;
        case MCU_RESET_CAUSE_LOW_POWER:
            reset_cause_name = "LOW_POWER_RESET";
            break;
        case MCU_RESET_CAUSE_WATCHDOG:
            reset_cause_name = "WATCHDOG_RESET";
            break;
        case MCU_RESET_CAUSE_SOFTWARE:
            reset_cause_name = "SOFTWARE_RESET";
            break;
        case MCU_RESET_CAUSE_POR:
            reset_cause_name = "POWER-ON_RESET (POR) / POWER-DOWN_RESET (PDR)";
            break;
        case MCU_RESET_CAUSE_EXTERNAL_PIN:
            reset_cause_name = "EXTERNAL_RESET_PIN_RESET";
            break;
        case MCU_RESET_CAUSE_BROWNOUT:
            reset_cause_name = "BROWNOUT_RESET (BOR)";
            break;
    }

    return reset_cause_name;
}

void halMcuJumpInRom(void) {}

void ASM_NOP(void)
{
    __NOP();
}

void ASM_BKPT(void)
{
    __BKPT(0);
}


void halMcuSleep(uint8_t sleepLevel)
{
    if (sleepLevel >= STM32F0_POWER_MODE_LENGTH)
    {
        return;
    }

    switch (sleepLevel)
    {
        case STM32F0_POWER_MODE_STOP_0:
            HAL_PWR_EnterSTOPMode(PWR_MAINREGULATOR_ON, PWR_STOPENTRY_WFI);
            break;
        case STM32F0_POWER_MODE_STOP_1:
            HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);
            break;
        case STM32F0_POWER_MODE_STANDBY:
            HAL_PWR_EnterSTANDBYMode();
            break;
        default:
            break;
    }
}

void task_enter_critical(void)
{
    __disable_irq();
}

void task_exit_critical(void)
{
    __enable_irq();
}
