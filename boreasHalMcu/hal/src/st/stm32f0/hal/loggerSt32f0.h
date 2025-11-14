/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "stm32f0xx.h"

int __io_putchar(int ch)
{
    // Standard output goes into ARM Instrumental trace MacroCell which is output to SWO
    ITM_SendChar(ch);
    return ch;
}
