/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct uartStruct Uart;

typedef int32_t (*UartEnable)(const Uart* uart);

typedef int32_t (*UartDisable)(const Uart* uart);

typedef int32_t (*UartGetRxCount)(const Uart* uart);

typedef int32_t (*UartReceive)(const Uart* uart, void* data, size_t num);

typedef int32_t (*UartSend)(const Uart* uart, const void* data, size_t num);

struct uartStruct
{
    UartEnable enable;
    UartDisable disable;
    UartGetRxCount getRxCount;
    UartReceive receive;
    UartSend send;
};
