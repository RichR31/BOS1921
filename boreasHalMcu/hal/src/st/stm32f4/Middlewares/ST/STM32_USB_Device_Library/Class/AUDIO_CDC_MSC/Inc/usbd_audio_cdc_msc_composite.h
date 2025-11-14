/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#ifndef STM32F4_USBD_CDC_MSC_COMPOSITE_H
#define STM32F4_USBD_CDC_MSC_COMPOSITE_H
#define MSC_MAX_FS_PACKET            64U
#define MSC_MAX_HS_PACKET            64U

#define BOT_GET_MAX_LUN              0xFE
#define BOT_RESET                    0xFF
#define USB_MSC_CONFIG_DESC_SIZ      32





#define AUDIO_SPEAKER_INTERFACE      0x00U
#define AUDIO_STREAMING_INTERFACE    0x01U

#define CDC_CMD_INTERFACE            0x02U  /* EP1 for data IN */
#define CDC_DATA_INTERFACE           0x03U  /* EP1 for data IN */

#define MSC_INTERFACE                0x04U




#define CDC_DATA_IN_EP               0x81U  /* EP1 for data IN */
#define CDC_DATA_OUT_EP              0x01U  /* EP1 for data OUT */
#define CDC_CMD_IN_EP                0x82U  /* EP2 for CDC commands */

#define MSC_EP_IN_ADDR               0x83U
#define MSC_EP_OUT_ADDR              0x03U

#define AUDIO_OUT_EP                 0x04U



#ifndef CDC_HS_BINTERVAL
#define CDC_HS_BINTERVAL                            0x10U
#endif /* CDC_HS_BINTERVAL */

#ifndef CDC_FS_BINTERVAL
#define CDC_FS_BINTERVAL                            0x10U
#endif /* CDC_FS_BINTERVAL */

/* CDC Endpoints parameters: you can fine tune these values depending on the needed baudrates and performance. */
#define CDC_DATA_HS_MAX_PACKET_SIZE                 64U  /* Endpoint IN & OUT Packet size */
#define CDC_DATA_FS_MAX_PACKET_SIZE                 64U  /* Endpoint IN & OUT Packet size */
#define CDC_CMD_PACKET_SIZE                         8U  /* Control Endpoint Packet size */

#define USB_CDC_CONFIG_DESC_SIZ                     75U
#define CDC_DATA_HS_IN_PACKET_SIZE                  CDC_DATA_HS_MAX_PACKET_SIZE
#define CDC_DATA_HS_OUT_PACKET_SIZE                 CDC_DATA_HS_MAX_PACKET_SIZE

#define CDC_DATA_FS_IN_PACKET_SIZE                  CDC_DATA_FS_MAX_PACKET_SIZE
#define CDC_DATA_FS_OUT_PACKET_SIZE                 CDC_DATA_FS_MAX_PACKET_SIZE

#include "usbd_audio.h"
#include "usbd_msc.h"
#include "usbd_cdc.h"


extern USBD_ClassTypeDef USBD_AUDIO_CDC_MSC_COMPOSITE;

uint8_t USBD_AUDIO_MSC_RegisterInterface(USBD_HandleTypeDef *pdev, USBD_AUDIO_ItfTypeDef *audioIf,
                                         USBD_CDC_ItfTypeDef  *cdcIf, USBD_StorageTypeDef* mscIf);

#endif //STM32F4_USBD_CDC_MSC_COMPOSITE_H
