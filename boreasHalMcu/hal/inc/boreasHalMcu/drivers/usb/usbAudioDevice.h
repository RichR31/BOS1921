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

typedef bool (*UsbAudioOutputInitCb)(uint32_t audioFreq, uint32_t volume, uint32_t options);
typedef bool (*UsbAudioOutputDeInitCb)(uint32_t options);
typedef bool (*UsbAudioOutputAudioCmdCb)(uint8_t* pbuf, uint32_t size, uint8_t cmd);
typedef bool (*UsbAudioOutputVolumeCtlCb)(uint8_t vol);
typedef bool (*UsbAudioOutputMuteCtlCb)(uint8_t cmd);
typedef bool (*UsbAudioOutputDataCb)(uint8_t* pbuf, uint32_t size, uint8_t cmd);
typedef bool (*UsbAudioOutputGetStateCb)(void);

typedef struct
{
    UsbAudioOutputInitCb initCb;
    UsbAudioOutputDeInitCb deInitCb;
    UsbAudioOutputAudioCmdCb audioCmdCb;
    UsbAudioOutputVolumeCtlCb volumeCtlCb;
    UsbAudioOutputMuteCtlCb muteCtlCb;
    UsbAudioOutputDataCb outputDataCb;
    UsbAudioOutputGetStateCb getStateCb;
} UsbAudioDeviceListener;


bool usbAudioDeviceInit(const UsbAudioDeviceListener* listener);

bool usbAudioDeviceDeInit(void);

#ifdef __cplusplus
}
#endif
