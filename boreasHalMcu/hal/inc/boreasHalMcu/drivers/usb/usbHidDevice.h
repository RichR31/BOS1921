/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool usbHidDeviceInit(void);

bool usbHidDeviceDeInit(void);

uint8_t usbHidDeviceSendReport(uint8_t* report, uint16_t len);

#ifdef __cplusplus
}
#endif
