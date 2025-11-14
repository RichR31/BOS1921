/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */


#pragma once

#include "ioExpander/ioExpander.h"

IoExpanderDriver* tca9554aDriverInit(const IoExpanderDriverConf* conf);

void tca9554aDriverRoutine(void);
