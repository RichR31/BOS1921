/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "boreasHalMcu/hal/halMcu.h"
#include "stm32f4xx_hal_cortex.h"

void halMcuReboot(void)
{
    HAL_NVIC_SystemReset();
}

#define SYSMEM_ADDRESS (uint32_t)0x1FFF0000
typedef void (*pFunction)(void);

void halMcuJumpInRom(void)
{
    uint32_t JumpAddress = *(__IO uint32_t*)(SYSMEM_ADDRESS + 4);
    pFunction Jump = (pFunction)JumpAddress;

    HAL_RCC_DeInit();

    /*
     * Disable EXTI interrupts and events to prevent having problems with them in bootloader
     */
    EXTI->IMR = 0;
    EXTI->EMR = 0;

    HAL_DeInit();

    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL = 0;

    __HAL_RCC_SYSCFG_CLK_ENABLE();

    __HAL_SYSCFG_REMAPMEMORY_SYSTEMFLASH();
    __set_MSP(*(__IO uint32_t*)SYSMEM_ADDRESS);

    __asm volatile(" mov r0, #0			\n" /* Clear the bit that indicates the FPU is in use, see comment above. */
                   " msr control, r0		\n");

    Jump();
}

void halMcuSleep(uint8_t sleepLevel)
{
    // Remove unused parameter warning
    (void)sleepLevel;
}

void ASM_NOP(void)
{
    __NOP();
}

void ASM_BKPT(void)
{
    __BKPT(0);
}

bool halMcuWatchdogInit(uint32_t waitPeriodInMs)
{
    // Remove unused parameter warning
    (void)waitPeriodInMs;
    return true;
}

void halMcuWatchDogReload(void) {}

McuResetCause halMcuGetResetCause(void)
{
    return MCU_RESET_CAUSE_UNKNOWN;
}

const char* halMcuGetResetCauseName(McuResetCause reset_cause)
{
    // Remove unused parameter warning
    (void)reset_cause;

    return "";
}

void task_enter_critical(void)
{
    __disable_irq();
}

void task_exit_critical(void)
{
    __enable_irq();
}
