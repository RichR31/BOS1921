/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

/*
 * The 4 functions defined below are to be implemented by the user when porting the code to a new platform. The application
 * code relies on these 4 functions to interact with the hardware.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool initBoard(void);
bool i2cWrite(uint16_t address, void* data, size_t num);
bool i2cRead(uint16_t address, void* data, size_t num);
void waitMs(uint32_t timeMs);