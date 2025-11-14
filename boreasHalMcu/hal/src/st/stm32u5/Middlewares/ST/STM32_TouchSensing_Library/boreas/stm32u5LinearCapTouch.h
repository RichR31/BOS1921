#pragma once

#include "tsl.h"
#include "boreasHalMcu/drivers/capTouch/linearCapTouch.h"

const LinearCapTouch* stm32u5LinearCapTouchInit(const TSL_LinRot_T* linRot);
void stm32u5LinearCapTouchProcessData(void);