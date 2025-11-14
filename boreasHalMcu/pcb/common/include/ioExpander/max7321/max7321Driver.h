/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

/**
 * @brief MAX7321 is a OPEN_DRAIN IO port expander
 * As read in the datasheet page 6:
 * "Any port can be configured as a logic input by setting the port output logic-high (logic-high for an open-drain
 * output is high impedance)."
 */

#include "bsp/drivers/gpio/ioExpander/ioExpander.h"

bool max7321DriverUnInit(const IoExpanderDriver* driver);
const IoExpanderDriver* max7321DriverInit(const IoExpanderDriverConf* conf);
