/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

typedef bool (*UsbMassStorageInit)(uint8_t lun);
typedef bool (*UsbMassStorageGetCapacity)(uint8_t lun, uint32_t* block_num, uint16_t* block_size);
typedef bool (*UsbMassStorageIsReady)(uint8_t lun);
typedef bool (*UsbMassStorageIsWriteProtected)(uint8_t lun);
typedef bool (*UsbMassStorageRead)(uint8_t lun, uint8_t* buf, uint32_t blk_addr, uint16_t blk_len);
typedef bool (*UsbMassStorageWrite)(uint8_t lun, uint8_t* buf, uint32_t blk_addr, uint16_t blk_len);
typedef uint8_t (*UsbMassStorageGetMaxLun)(void);

typedef struct
{
    UsbMassStorageInit init;
    UsbMassStorageGetCapacity getCapacity;
    UsbMassStorageIsReady isReady;
    UsbMassStorageIsWriteProtected isWriteProtected;
    UsbMassStorageRead read;
    UsbMassStorageWrite write;
    UsbMassStorageGetMaxLun getMaxLun;
    int8_t* inquiry;
} UsbStorageDef;


bool usbMassStorageDeviceInit(const UsbStorageDef* def);

bool usbMassStorageDeviceDeInit(void);

#ifdef __cplusplus
}
#endif
