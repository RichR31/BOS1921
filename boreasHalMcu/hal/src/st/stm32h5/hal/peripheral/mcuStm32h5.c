/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "stm32h5xx_hal.h"
#include "stm32h5xx_hal_cortex.h"

void halMcuReboot(void)
{
    HAL_NVIC_SystemReset();
}

#define SYSMEM_ADDRESS (uint32_t)0x1FF00000
// TODO Where to define the exact MCU used? Start address varies within H5XX devices
#define BOOTLOADER_START_ADDRESS_H5A                                                                                   \
    (uint32_t)0x1FF0A000 // Found in AN2606 Bootloader Configuration->System Memory->Bootloader Start Address


#define BOOTLOADER_START_ADDRESS_H54_H55 (uint32_t)0x1FF09800 // TODO put here as an example of different address

typedef void (*pFunction)(void);

void halMcuJumpInRom(void)
{
    uint32_t JumpAddress = *(__IO uint32_t*)(BOOTLOADER_START_ADDRESS_H5A + 4);
    pFunction Jump = (pFunction)JumpAddress;

    HAL_RCC_DeInit();

    /*
     * Disable EXTI interrupts and events to prevent having problems with them in bootloader
     */
    EXTI->IMR1 = 0;
    EXTI->EMR1 = 0;

    HAL_DeInit();

    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL = 0;

    //__HAL_RCC_SYSCLK_CLK_ENABLE();

    //__HAL_SYSCFG_REMAPMEMORY_SYSTEMFLASH();
    __set_MSP(*(__IO uint32_t*)BOOTLOADER_START_ADDRESS_H5A);

    __asm volatile(" mov r0, #0			\n" /* Clear the bit that indicates the FPU is in use, see comment above. */
                   " msr control, r0		\n");

    Jump();
}

void halMcuSleep(uint8_t sleepLevel) {}

void ASM_NOP(void)
{
    __NOP();
}

void ASM_BKPT(void)
{
    __BKPT(0);
}

void task_enter_critical(void)
{
    __disable_irq();
}

void task_exit_critical(void)
{
    __enable_irq();
}
