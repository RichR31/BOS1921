// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHE R IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
#pragma once

#include <boreasHalMcu/drivers/usb/usb.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "stm32h5xx_hal_pcd.h"
#include "usbd_def.h"

/**
 *
 */
typedef struct
{
    PCD_HandleTypeDef pcdhandle;
    USBD_HandleTypeDef usbHandle;
    uint32_t preemptPriority;
    uint32_t subPriority;

    const char* name;
} Stm32H5UsbHal;


const Usb* halUsbInit(Stm32H5UsbHal* usbHal);
