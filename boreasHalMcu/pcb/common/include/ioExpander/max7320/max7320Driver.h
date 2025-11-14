/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

// MAX7320 is a PUSH_PULL OUTPUT port expander

#include "ioExpander/ioExpander.h"

const IoExpanderDriver* max7320DriverInit(const IoExpanderDriverConf* conf);
