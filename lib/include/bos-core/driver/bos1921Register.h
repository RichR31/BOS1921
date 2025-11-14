/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <boreasUtils/registerUtils.h>
#include <stdint.h>

#define BOS1921_I2C_DEFAULT_ADDRESS (0x44)

#define BOS1921_ADDRESS_REFERENCE_REG (0x0000)
#define BOS1921_ADDRESS_ION_BL_REG (0x0001)
#define BOS1921_ADDRESS_DEADTIME_REG (0x0002)
#define BOS1921_ADDRESS_KP_REG (0x0003)
#define BOS1921_ADDRESS_KPA_KI_REG (0x0004)
#define BOS1921_ADDRESS_CONFIG_REG (0x0005)
#define BOS1921_ADDRESS_PARCAP_REG (0x0006)
#define BOS1921_ADDRESS_SUP_RISE_REG (0x0007)
#define BOS1921_ADDRESS_INT_ENABLE_REG (0x0008)
#define BOS1921_ADDRESS_SENSING_REG (0x0009)
#define BOS1921_ADDRESS_TRIM_REG (0x000A)
#define BOS1921_ADDRESS_COMM_REG (0x000B)
#define BOS1921_ADDRESS_VFEEDBACK_REG (0x000F)
#define BOS1921_ADDRESS_IC_STATUS_REG (0x0010)
#define BOS1921_ADDRESS_FIFO_STATE_REG (0x0011)
#define BOS1921_ADDRESS_SENSE_VALUE_REG (0x0018)
#define BOS1921_ADDRESS_RAM_DATA_REG (0x001B)
#define BOS1921_OFFSET_GAIN1 (0x001C)
#define BOS1921_OFFSET_GAIN0 (0x001D)
#define BOS1921_ADDRESS_CHIP_ID_REG (0x001E)
#define BOS1921_ADDRESS_INT_STATUS_REG (0x001F)
#define BOS1921_LAST_REGISTER_ADDRESS (BOS1921_ADDRESS_INT_STATUS_REG)

#define BOS1921_NBR_OF_REGISTER (BOS1921_LAST_REGISTER_ADDRESS + 1)

#define BOS1921_RAM_WAVE_BLOCK_SIZE (3 * sizeof(uint16_t))
#define BOS1921_RAM_SLICE_BLOCK_SIZE (3 * sizeof(uint16_t))
#define BOS1921_RAM_SLICE_BLOCK_SIZE (3 * sizeof(uint16_t))
#define BOS1921_RAM_SYNTHESIS_PAYLOAD_SIZE (1 * sizeof(uint16_t))

typedef enum
{
    BOS1921_BIPOLAR = 0x0,
    BOS1921_UNIPOLAR_POSITIVE = 0x1,
    BOS1921_Reserved = 0x2,
    BOS1921_UNIPOLAR_NEGATIVE = 0x3,
} Bos1921SynthSliceMode;

typedef enum
{
    BOS1921_SHAPE_0MS = 0x0,
    BOS1921_SHAPE_32MS,
    BOS1921_SHAPE_64MS,
    BOS1921_SHAPE_96MS,
    BOS1921_SHAPE_128MS,
    BOS1921_SHAPE_160MS,
    BOS1921_SHAPE_192MS,
    BOS1921_SHAPE_224MS,
    BOS1921_SHAPE_256MS,
    BOS1921_SHAPE_512MS,
    BOS1921_SHAPE_768MS,
    BOS1921_SHAPE_1024MS,
    BOS1921_SHAPE_1280MS,
    BOS1921_SHAPE_1536MS,
    BOS1921_SHAPE_1792MS,
    BOS1921_SHAPE_2048MS
} Bos1921ShapeUpDown;

//***********************************************
//		REFERENCE register - address 0x00
//***********************************************
#define BOS1921_REFERENCE_REG_DATA_SYNTH_MASK ((uint16_t)0xFFFF)
#define BOS1921_REFERENCE_REG_DATA_FIFO_MASK ((uint16_t)0x0FFF)

#define BOS1921_REFERENCE_REG_DATA_SHIFT (0)

#define BOS1921_REFERENCE_REG_WRITE_DATA_FIFO(reg, value)                                                              \
    SET_VALUE(reg, BOS1921_REFERENCE_REG_DATA_FIFO_MASK, BOS1921_REFERENCE_REG_DATA_SHIFT, value)
#define BOS1921_REFERENCE_REG_WRITE_DATA_SYNTH(reg, value)                                                             \
    SET_VALUE(reg, BOS1921_REFERENCE_REG_DATA_SYNTH_MASK, BOS1921_REFERENCE_REG_DATA_SHIFT, value)

#define BOS1921_REFERENCE_REG_READ_DATA_FIFO(reg)                                                                      \
    GET_VALUE(reg, BOS1921_REFERENCE_REG_DATA_FIFO_MASK, BOS1921_REFERENCE_REG_DATA_SHIFT)
#define BOS1921_REFERENCE_REG_READ_DATA_SYNTH(reg)                                                                     \
    GET_VALUE(reg, BOS1921_REFERENCE_REG_DATA_SYNTH_MASK, BOS1921_REFERENCE_REG_DATA_SHIFT)

//***********************************************
//		ION_BL register - address 0x01
//***********************************************
#define BOS1921_ION_BL_REG_ION_SCALE_MASK ((uint16_t)0x00FF)
#define BOS1921_ION_BL_REG_SB_MASK ((uint16_t)0x0300)
#define BOS1921_ION_BL_REG_FSWMAX_MASK ((uint16_t)0x0C00)

#define BOS1921_ION_BL_REG_ION_SCALE_SHIFT (0)
#define BOS1921_ION_BL_REG_SB_SHIFT (8)
#define BOS1921_ION_BL_REG_FSWMAX_SHIFT (10)

#define BOS1921_ION_BL_REG_FSWMAX_1MHZ ((uint16_t)0)
#define BOS1921_ION_BL_REG_FSWMAX_833KHZ ((uint16_t)1)
#define BOS1921_ION_BL_REG_FSWMAX_666KHZ ((uint16_t)2)
#define BOS1921_ION_BL_REG_FSWMAX_500KHZ ((uint16_t)3)

#define BOS1921_ION_BL_REG_WRITE_ION_SCALE(reg, value)                                                                 \
    SET_VALUE(reg, BOS1921_ION_BL_REG_ION_SCALE_MASK, BOS1921_ION_BL_REG_ION_SCALE_SHIFT, value)
#define BOS1921_ION_BL_REG_WRITE_SB(reg, value)                                                                        \
    SET_VALUE(reg, BOS1921_ION_BL_REG_SB_MASK, BOS1921_ION_BL_REG_SB_SHIFT, value)
#define BOS1921_ION_BL_REG_WRITE_FSWMAX(reg, value)                                                                    \
    SET_VALUE(reg, BOS1921_ION_BL_REG_FSWMAX_MASK, BOS1921_ION_BL_REG_FSWMAX_SHIFT, value)

#define BOS1921_ION_BL_REG_READ_ION_SCALE(reg)                                                                         \
    GET_VALUE(reg, BOS1921_ION_BL_REG_ION_SCALE_MASK, BOS1921_ION_BL_REG_ION_SCALE_SHIFT)
#define BOS1921_ION_BL_REG_READ_SB(reg) GET_VALUE(reg, BOS1921_ION_BL_REG_SB_MASK, BOS1921_ION_BL_REG_SB_SHIFT)
#define BOS1921_ION_BL_REG_READ_FSWMAX(reg)                                                                            \
    GET_VALUE(reg, BOS1921_ION_BL_REG_FSWMAX_MASK, BOS1921_ION_BL_REG_FSWMAX_SHIFT)

//***********************************************
//		DEADTIME register - address 0x02
//***********************************************
#define BOS1921_DEADTIME_REG_DLS_MASK ((uint16_t)0x001F)
#define BOS1921_DEADTIME_REG_DHS_MASK ((uint16_t)0x0FE0)

#define BOS1921_DEADTIME_REG_DLS_SHIFT (0)
#define BOS1921_DEADTIME_REG_DHS_SHIFT (5)

#define BOS1921_DEADTIME_REG_WRITE_DLS(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_DEADTIME_REG_DLS_MASK, BOS1921_DEADTIME_REG_DLS_SHIFT, value)
#define BOS1921_DEADTIME_REG_WRITE_DHS(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_DEADTIME_REG_DHS_MASK, BOS1921_DEADTIME_REG_DHS_SHIFT, value)

#define BOS1921_DEADTIME_REG_READ_DLS(reg) GET_VALUE(reg, BOS1921_DEADTIME_REG_DLS_MASK, BOS1921_DEADTIME_REG_DLS_SHIFT)
#define BOS1921_DEADTIME_REG_READ_DHS(reg) GET_VALUE(reg, BOS1921_DEADTIME_REG_DHS_MASK, BOS1921_DEADTIME_REG_DHS_SHIFT)

//***********************************************
//		KP register - address 0x03
//***********************************************
#define BOS1921_KP_REG_KP_MASK ((uint16_t)0x07FF)
#define BOS1921_KP_REG_XTRIGR_MASK ((uint16_t)0x0800)
#define BOS1921_KP_REG_XTRIGF_MASK ((uint16_t)0x1000)

#define BOS1921_KP_REG_KP_SHIFT (0)
#define BOS1921_KP_REG_XTRIGR_SHIFT (11)
#define BOS1921_KP_REG_XTRIGF_SHIFT (12)

#define BOS1921_KP_REG_WRITE_KP(reg, value) SET_VALUE(reg, BOS1921_KP_REG_KP_MASK, BOS1921_KP_REG_KP_SHIFT, value)
#define BOS1921_KP_REG_WRITE_XTRIGR(reg, value)                                                                        \
    SET_VALUE(reg, BOS1921_KP_REG_XTRIGR_MASK, BOS1921_KP_REG_XTRIGR_SHIFT, value)
#define BOS1921_KP_REG_WRITE_XTRIGF(reg, value)                                                                        \
    SET_VALUE(reg, BOS1921_KP_REG_XTRIGF_MASK, BOS1921_KP_REG_XTRIGF_SHIFT, value)

#define BOS1921_KP_REG_READ_KP(reg) GET_VALUE(reg, BOS1921_KP_REG_KP_MASK, BOS1921_KP_REG_KP_SHIFT)
#define BOS1921_KP_REG_READ_XTRIGR(reg) GET_VALUE(reg, BOS1921_KP_REG_XTRIGR_MASK, BOS1921_KP_REG_XTRIGR_SHIFT)
#define BOS1921_KP_REG_READ_XTRIGF(reg) GET_VALUE(reg, BOS1921_KP_REG_XTRIGF_MASK, BOS1921_KP_REG_XTRIGF_SHIFT)

//***********************************************
//		KPA_KI register - address 0x04
//***********************************************
#define BOS1921_KPA_KI_REG_KPA_MASK ((uint16_t)0x00FF)
#define BOS1921_KPA_KI_KIBASE_MASK ((uint16_t)0x0F00)

#define BOS1921_KPA_KI_REG_KPA_SHIFT (0)
#define BOS1921_KPA_KI_REG_KIBASE_SHIFT (8)

#define BOS1921_KPA_KI_REG_WRITE_KPA(reg, value)                                                                       \
    SET_VALUE(reg, BOS1921_KPA_KI_REG_KPA_MASK, BOS1921_KPA_KI_REG_KPA_SHIFT, value)
#define BOS1921_KPA_KI_REG_WRITE_KIBASE(reg, value)                                                                    \
    SET_VALUE(reg, BOS1921_KPA_KI_REG_KIBASE_MASK, BOS1921_KPA_KI_KIBASE_SHIFT, value)

#define BOS1921_KPA_KI_REG_READ_KPA(reg) GET_VALUE(reg, BOS1921_KPA_KI_REG_KPA_MASK, BOS1921_KPA_KI_REG_KPA_SHIFT)
#define BOS1921_KPA_KI_REG_READ_KIBASE(reg) GET_VALUE(reg, BOS1921_KPA_KI_KIBASE_MASK, BOS1921_KPA_KI_REG_KIBASE_SHIFT)

//***********************************************
//		CONFIG register - address 0x05
//***********************************************
typedef enum
{
    BOS1921_HAPTIC_MODE_DIRECT = 0,
    BOS1921_HAPTIC_MODE_FIFO,
    BOS1921_HAPTIC_MODE_RAM_PLAYBACK,
    BOS1921_HAPTIC_MODE_RAM_SYNTHESIS,
} Bos1921HapticMode;

typedef enum
{
    BOS1921_STATE_IDLE = 0,
    BOS1921_STATE_CALIBRATION,
    BOS1921_STATE_RUN,
    BOS1921_STATE_ERROR,
} Bos1921State;

#define BOS1921_CONFIG_REG_PLAY_SRATE_MASK ((uint16_t)0x0007)
#define BOS1921_CONFIG_REG_DS_MASK ((uint16_t)0x0008)
#define BOS1921_CONFIG_REG_OE_MASK ((uint16_t)0x0010)
#define BOS1921_CONFIG_REG_POL_SENS_MASK ((uint16_t)0x0020)
#define BOS1921_CONFIG_REG_RST_MASK ((uint16_t)0x0040)
#define BOS1921_CONFIG_REG_SYNC_MASK ((uint16_t)0x0080)
#define BOS1921_CONFIG_REG_RET_MASK ((uint16_t)0x0100)
#define BOS1921_CONFIG_REG_PLAY_MODE_MASK ((uint16_t)0x0600)
#define BOS1921_CONFIG_REG_GAIND_MASK ((uint16_t)0x0800)
#define BOS1921_CONFIG_REG_GAINS_MASK ((uint16_t)0x1000)
#define BOS1921_CONFIG_REG_SENSE_MASK ((uint16_t)0x2000)
#define BOS1921_CONFIG_REG_AUTO_MASK ((uint16_t)0x4000)
#define BOS1921_CONFIG_REG_ONCOMP_MASK ((uint16_t)0x8000)

#define BOS1921_CONFIG_REG_PLAY_SRATE_SHIFT (0)
#define BOS1921_CONFIG_REG_DS_SHIFT (3)
#define BOS1921_CONFIG_REG_OE_SHIFT (4)
#define BOS1921_CONFIG_REG_POL_SENS_SHIFT (5)
#define BOS1921_CONFIG_REG_RST_SHIFT (6)
#define BOS1921_CONFIG_REG_SYNC_SHIFT (7)
#define BOS1921_CONFIG_REG_RET_SHIFT (8)
#define BOS1921_CONFIG_REG_PLAY_MODE_SHIFT (9)
#define BOS1921_CONFIG_REG_GAIND_SHIFT (11)
#define BOS1921_CONFIG_REG_GAINS_SHIFT (12)
#define BOS1921_CONFIG_REG_SENSE_SHIFT (13)
#define BOS1921_CONFIG_REG_AUTO_SHIFT (14)
#define BOS1921_CONFIG_REG_ONCOMP_SHIFT (15)

#define BOS1921_CONFIG_REG_RET_DISABLED (0)
#define BOS1921_CONFIG_REG_RET_ENABLED (1)

#define BOS1921_CONFIG_REG_ONCOMP_INACTIVE ((uint16_t)0)
#define BOS1921_CONFIG_REG_ONCOMP_ACTIVE ((uint16_t)1)
#define BOS1921_CONFIG_REG_ONCOMP_VALUE(value)                                                                         \
    (((value) << BOS1921_CONFIG_REG_ONCOMP_SHIFT) & BOS1921_CONFIG_REG_ONCOMP_MASK)

#define BOS1921_CONFIG_REG_GAINS_HIGH_SENSITIVITY ((uint16_t)1)
#define BOS1921_CONFIG_REG_GAINS_LOW_SENSITIVITY ((uint16_t)0)
#define BOS1921_CONFIG_REG_GAINS_VALUE(value)                                                                          \
    (((value) << BOS1921_CONFIG_REG_GAINS_SHIFT) & BOS1921_CONFIG_REG_GAINS_MASK)

#define BOS1921_CONFIG_REG_POLARITY_POSITIVE_VALUE ((uint16_t)0)
#define BOS1921_CONFIG_REG_POLARITY_NEGATIVE_VALUE ((uint16_t)1)
#define BOS1921_CONFIG_REG_POL_SENS_VALUE(value)                                                                       \
    (((value) << BOS1921_CONFIG_REG_POL_SENS_SHIFT) & BOS1921_CONFIG_REG_POL_SENS_MASK)

#define BOS1921_CONFIG_REG_WRITE_PLAY_SRATE(reg, value)                                                                \
    SET_VALUE(reg, BOS1921_CONFIG_REG_PLAY_SRATE_MASK, BOS1921_CONFIG_REG_PLAY_SRATE_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_DS(reg, value)                                                                        \
    SET_VALUE(reg, BOS1921_CONFIG_REG_DS_MASK, BOS1921_CONFIG_REG_DS_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_OE(reg, value)                                                                        \
    SET_VALUE(reg, BOS1921_CONFIG_REG_OE_MASK, BOS1921_CONFIG_REG_OE_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_POL_SENS(reg, value)                                                                  \
    SET_VALUE(reg, BOS1921_CONFIG_REG_POL_SENS_MASK, BOS1921_CONFIG_REG_POL_SENS_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_RST(reg, value)                                                                       \
    SET_VALUE(reg, BOS1921_CONFIG_REG_RST_MASK, BOS1921_CONFIG_REG_RST_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_SYNC(reg, value)                                                                      \
    SET_VALUE(reg, BOS1921_CONFIG_REG_SYNC_MASK, BOS1921_CONFIG_REG_SYNC_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_RET(reg, value)                                                                       \
    SET_VALUE(reg, BOS1921_CONFIG_REG_RET_MASK, BOS1921_CONFIG_REG_RET_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_PLAY_MODE(reg, value)                                                                 \
    SET_VALUE(reg, BOS1921_CONFIG_REG_PLAY_MODE_MASK, BOS1921_CONFIG_REG_PLAY_MODE_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_GAIND(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_CONFIG_REG_GAIND_MASK, BOS1921_CONFIG_REG_GAIND_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_GAINS(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_CONFIG_REG_GAINS_MASK, BOS1921_CONFIG_REG_GAINS_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_SENSE(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_CONFIG_REG_SENSE_MASK, BOS1921_CONFIG_REG_SENSE_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_AUTO(reg, value)                                                                      \
    SET_VALUE(reg, BOS1921_CONFIG_REG_AUTO_MASK, BOS1921_CONFIG_REG_AUTO_SHIFT, value)
#define BOS1921_CONFIG_REG_WRITE_ONCOMP(reg, value)                                                                    \
    SET_VALUE(reg, BOS1921_CONFIG_REG_ONCOMP_MASK, BOS1921_CONFIG_REG_ONCOMP_SHIFT, value)

#define BOS1921_CONFIG_REG_READ_PLAY_SRATE(reg)                                                                        \
    GET_VALUE(reg, BOS1921_CONFIG_REG_PLAY_SRATE_MASK, BOS1921_CONFIG_REG_PLAY_SRATE_SHIFT)
#define BOS1921_CONFIG_REG_READ_DS(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_DS_MASK, BOS1921_CONFIG_REG_DS_SHIFT)
#define BOS1921_CONFIG_REG_READ_OE(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_OE_MASK, BOS1921_CONFIG_REG_OE_SHIFT)
#define BOS1921_CONFIG_REG_READ_POL_SENS(reg)                                                                          \
    GET_VALUE(reg, BOS1921_CONFIG_REG_POL_SENS_MASK, BOS1921_CONFIG_REG_POL_SENS_SHIFT)
#define BOS1921_CONFIG_REG_READ_RST(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_RST_MASK, BOS1921_CONFIG_REG_RST_SHIFT)
#define BOS1921_CONFIG_REG_READ_SYNC(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_SYNC_MASK, BOS1921_CONFIG_REG_SYNC_SHIFT)
#define BOS1921_CONFIG_REG_READ_RET(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_RET_MASK, BOS1921_CONFIG_REG_RET_SHIFT)
#define BOS1921_CONFIG_REG_READ_PLAY_MODE(reg)                                                                         \
    GET_VALUE(reg, BOS1921_CONFIG_REG_PLAY_MODE_MASK, BOS1921_CONFIG_REG_PLAY_MODE_SHIFT)
#define BOS1921_CONFIG_REG_READ_GAIND(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_GAIND_MASK, BOS1921_CONFIG_REG_GAIND_SHIFT)
#define BOS1921_CONFIG_REG_READ_GAINS(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_GAINS_MASK, BOS1921_CONFIG_REG_GAINS_SHIFT)
#define BOS1921_CONFIG_REG_READ_SENSE(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_SENSE_MASK, BOS1921_CONFIG_REG_SENSE_SHIFT)
#define BOS1921_CONFIG_REG_READ_AUTO(reg) GET_VALUE(reg, BOS1921_CONFIG_REG_AUTO_MASK, BOS1921_CONFIG_REG_AUTO_SHIFT)
#define BOS1921_CONFIG_REG_READ_ONCOMP(reg)                                                                            \
    GET_VALUE(reg, BOS1921_CONFIG_REG_ONCOMP_MASK, BOS1921_CONFIG_REG_ONCOMP_SHIFT)

//***********************************************
//		PARCAP register - address 0x06
//***********************************************
#define BOS1921_PARCAP_REG_PARCAP_MASK ((uint16_t)0x00FF)
#define BOS1921_PARCAP_REG_UPI_MASK ((uint16_t)0x0200)
#define BOS1921_PARCAP_REG_CCM_MASK ((uint16_t)0x0400)

#define BOS1921_PARCAP_REG_PARCAP_SHIFT (0)
#define BOS1921_PARCAP_REG_UPI_SHIFT (9)
#define BOS1921_PARCAP_REG_CCM_SHIFT (10)

#define BOS1921_PARCAP_REG_WRITE_PARCAP(reg, value)                                                                    \
    SET_VALUE(reg, BOS1921_PARCAP_REG_PARCAP_MASK, BOS1921_PARCAP_REG_PARCAP_SHIFT, value)
#define BOS1921_PARCAP_REG_WRITE_UPI(reg, value)                                                                       \
    SET_VALUE(reg, BOS1921_PARCAP_REG_UPI_MASK, BOS1921_PARCAP_REG_UPI_SHIFT, value)
#define BOS1921_PARCAP_REG_WRITE_CCM(reg, value)                                                                       \
    SET_VALUE(reg, BOS1921_PARCAP_REG_CCM_MASK, BOS1921_PARCAP_REG_CCM_SHIFT, value)

#define BOS1921_PARCAP_REG_READ_PARCAP(reg)                                                                            \
    GET_VALUE(reg, BOS1921_PARCAP_REG_PARCAP_MASK, BOS1921_PARCAP_REG_PARCAP_SHIFT)
#define BOS1921_PARCAP_REG_READ_UPI(reg) GET_VALUE(reg, BOS1921_PARCAP_REG_UPI_MASK, BOS1921_PARCAP_REG_UPI_SHIFT)
#define BOS1921_PARCAP_REG_READ_CCM(reg) GET_VALUE(reg, BOS1921_PARCAP_REG_CCM_MASK, BOS1921_PARCAP_REG_CCM_SHIFT)

//***********************************************
//		SUP_RISE register - address 0x07
//***********************************************
#define BOS1921_SUP_RISE_REG_TI_RISE_MASK ((uint16_t)0x003F)
#define BOS1921_SUP_RISE_REG_VDD_MASK ((uint16_t)0x07C0)
#define BOS1921_SUP_RISE_REG_LP_MASK ((uint16_t)0x0800)
#define BOS1921_SUP_RISE_REG_I2C_ADDR_MASK ((uint16_t)0xF000)

#define BOS1921_SUP_RISE_REG_TI_RISE_SHIFT (0)
#define BOS1921_SUP_RISE_REG_VDD_SHIFT (6)
#define BOS1921_SUP_RISE_REG_LP_SHIFT (11)
#define BOS1921_SUP_RISE_REG_I2C_ADDR_SHIFT (12)

#define BOS1921_SUP_RISE_REG_WRITE_TI_RISE(reg, value)                                                                 \
    SET_VALUE(reg, BOS1921_SUP_RISE_REG_TI_RISE_MASK, BOS1921_SUP_RISE_REG_TI_RISE_SHIFT, value)
#define BOS1921_SUP_RISE_REG_WRITE_VDD(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_SUP_RISE_REG_VDD_MASK, BOS1921_SUP_RISE_REG_VDD_SHIFT, value)
#define BOS1921_SUP_RISE_REG_WRITE_LP(reg, value)                                                                      \
    SET_VALUE(reg, BOS1921_SUP_RISE_REG_LP_MASK, BOS1921_SUP_RISE_REG_LP_SHIFT, value)
#define BOS1921_SUP_RISE_REG_WRITE_I2C_ADDR(reg, value)                                                                \
    SET_VALUE(reg, BOS1921_SUP_RISE_REG_I2C_ADDR_MASK, BOS1921_SUP_RISE_REG_I2C_ADDR_SHIFT, value)

#define BOS1921_SUP_RISE_REG_READ_TI_RISE(reg)                                                                         \
    GET_VALUE(reg, BOS1921_SUP_RISE_REG_TI_RISE_MASK, BOS1921_SUP_RISE_REG_TI_RISE_SHIFT)
#define BOS1921_SUP_RISE_REG_READ_VDD(reg) GET_VALUE(reg, BOS1921_SUP_RISE_REG_VDD_MASK, BOS1921_SUP_RISE_REG_VDD_SHIFT)
#define BOS1921_SUP_RISE_REG_READ_LP(reg) GET_VALUE(reg, BOS1921_SUP_RISE_REG_LP_MASK, BOS1921_SUP_RISE_REG_LP_SHIFT)
#define BOS1921_SUP_RISE_REG_READ_I2C_ADDR(reg)                                                                        \
    GET_VALUE(reg, BOS1921_SUP_RISE_REG_I2C_ADDR_MASK, BOS1921_SUP_RISE_REG_I2C_ADDR_SHIFT)

//***********************************************
//		INT_ENABLE register - address 0x08
//***********************************************
#define BOS1921_INT_ENABLE_REG_IE_ERR_MASK ((uint16_t)0x0001)
#define BOS1921_INT_ENABLE_REG_IE_MAXP_MASK ((uint16_t)0x0002)
#define BOS1921_INT_ENABLE_REG_IE_PLAY_MASK ((uint16_t)0x0004)
#define BOS1921_INT_ENABLE_REG_IE_SENSF_MASK ((uint16_t)0x0008)
#define BOS1921_INT_ENABLE_REG_IE_MXERR_MASK ((uint16_t)0x0010)
#define BOS1921_INT_ENABLE_REG_IE_STCHG_MASK ((uint16_t)0x0020)
#define BOS1921_INT_ENABLE_REG_IE_FHE_MASK ((uint16_t)0x0040)

#define BOS1921_INT_ENABLE_REG_IE_ERR_SHIFT (0)
#define BOS1921_INT_ENABLE_REG_IE_MAXP_SHIFT (1)
#define BOS1921_INT_ENABLE_REG_IE_PLAY_SHIFT (2)
#define BOS1921_INT_ENABLE_REG_IE_SENSF_SHIFT (3)
#define BOS1921_INT_ENABLE_REG_IE_MXERR_SHIFT (4)
#define BOS1921_INT_ENABLE_REG_IE_STCHG_SHIFT (5)
#define BOS1921_INT_ENABLE_REG_IE_FHE_SHIFT (6)

#define BOS1921_INT_ENABLE_REG_WRITE_IE_ERR(reg, value)                                                                \
    SET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_ERR_MASK, BOS1921_INT_ENABLE_REG_IE_ERR_SHIFT, value)
#define BOS1921_INT_ENABLE_REG_WRITE_IE_MAXP(reg, value)                                                               \
    SET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_MAXP_MASK, BOS1921_INT_ENABLE_REG_IE_MAXP_SHIFT, value)
#define BOS1921_INT_ENABLE_REG_WRITE_IE_PLAY(reg, value)                                                               \
    SET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_PLAY_MASK, BOS1921_INT_ENABLE_REG_IE_PLAY_SHIFT, value)
#define BOS1921_INT_ENABLE_REG_WRITE_IE_SENSF(reg, value)                                                              \
    SET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_SENSF_MASK, BOS1921_INT_ENABLE_REG_IE_SENSF_SHIFT, value)
#define BOS1921_INT_ENABLE_REG_WRITE_IE_MXERR(reg, value)                                                              \
    SET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_MXERR_MASK, BOS1921_INT_ENABLE_REG_IE_MXERR_SHIFT, value)
#define BOS1921_INT_ENABLE_REG_WRITE_IE_STCHG(reg, value)                                                              \
    SET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_STCHG_MASK, BOS1921_INT_ENABLE_REG_IE_STCHG_SHIFT, value)
#define BOS1921_INT_ENABLE_REG_WRITE_IE_FHE(reg, value)                                                                \
    SET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_FHE_MASK, BOS1921_INT_ENABLE_REG_IE_FHE_SHIFT, value)

#define BOS1921_INT_ENABLE_REG_READ_IE_ERR(reg)                                                                        \
    GET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_ERR_MASK, BOS1921_INT_ENABLE_REG_IE_ERR_SHIFT)
#define BOS1921_INT_ENABLE_REG_READ_IE_MAXP(reg)                                                                       \
    GET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_MAXP_MASK, BOS1921_INT_ENABLE_REG_IE_MAXP_SHIFT)
#define BOS1921_INT_ENABLE_REG_READ_IE_PLAY(reg)                                                                       \
    GET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_PLAY_MASK, BOS1921_INT_ENABLE_REG_IE_PLAY_SHIFT)
#define BOS1921_INT_ENABLE_REG_READ_IE_SENSF(reg)                                                                      \
    GET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_SENSF_MASK, BOS1921_INT_ENABLE_REG_IE_SENSF_SHIFT)
#define BOS1921_INT_ENABLE_REG_READ_IE_MXERR(reg)                                                                      \
    GET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_MXERR_MASK, BOS1921_INT_ENABLE_REG_IE_MXERR_SHIFT)
#define BOS1921_INT_ENABLE_REG_READ_IE_STCHG(reg)                                                                      \
    GET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_STCHG_MASK, BOS1921_INT_ENABLE_REG_IE_STCHG_SHIFT)
#define BOS1921_INT_ENABLE_REG_READ_IE_FHE(reg)                                                                        \
    GET_VALUE(reg, BOS1921_INT_ENABLE_REG_IE_FHE_MASK, BOS1921_INT_ENABLE_REG_IE_FHE_SHIFT)

//***********************************************
//		SENSING register - address 0x09
//***********************************************

#define BOS1921_SENSING_REG_SIGN_ABOVE_THRESHOLD (0)
#define BOS1921_SENSING_REG_SIGN_BELOW_THRESHOLD (1)

#define BOS1921_SENSING_REG_STHRESH_MASK ((uint16_t)0x0FFF)
#define BOS1921_SENSING_REG_REP_MASK ((uint16_t)0x7000)
#define BOS1921_SENSING_REG_SIGN_MASK ((uint16_t)0x8000)

#define BOS1921_SENSING_REG_STHRESH_SHIFT (0)
#define BOS1921_SENSING_REG_REP_SHIFT (12)
#define BOS1921_SENSING_REG_SIGN_SHIFT (15)

#define BOS1921_SENSING_REG_WRITE_STHRESH(reg, value)                                                                  \
    SET_VALUE(reg, BOS1921_SENSING_REG_STHRESH_MASK, BOS1921_SENSING_REG_STHRESH_SHIFT, value)
#define BOS1921_SENSING_REG_WRITE_REP(reg, value)                                                                      \
    SET_VALUE(reg, BOS1921_SENSING_REG_REP_MASK, BOS1921_SENSING_REG_REP_SHIFT, value)
#define BOS1921_SENSING_REG_WRITE_SIGN(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_SENSING_REG_SIGN_MASK, BOS1921_SENSING_REG_SIGN_SHIFT, value)

#define BOS1921_SENSING_REG_READ_STHRESH(reg)                                                                          \
    GET_VALUE(reg, BOS1921_SENSING_REG_STHRESH_MASK, BOS1921_SENSING_REG_STHRESH_SHIFT)
#define BOS1921_SENSING_REG_READ_REP(reg) GET_VALUE(reg, BOS1921_SENSING_REG_REP_MASK, BOS1921_SENSING_REG_REP_SHIFT)
#define BOS1921_SENSING_REG_READ_SIGN(reg) GET_VALUE(reg, BOS1921_SENSING_REG_SIGN_MASK, BOS1921_SENSING_REG_SIGN_SHIFT)

//***********************************************
//		TRIM register - address 0x0A
//***********************************************
#define BOS1921_TRIMRW_READ_HW_FUSE (1)
#define BOS1921_TRIMRW_READ_TRIM_BLOCK (2)
#define BOS1921_TRIMRW_WRITE_TRIM_BLOCK (3)

#define BOS1921_TRIM_REG_TRIM_OSC_SIGN_BIT_MASK (0x0040)
#define BOS1921_TRIM_REG_TRIM_OSC_PROPAGATE_SIGN(value) (value | 0xFF80)
#define BOS1921_TRIM_REG_TRIM_OSC_MIN_VALUE (-64)
#define BOS1921_TRIM_REG_TRIM_OSC_MAX_VALUE (63)

#define BOS1921_TRIM_REG_TRIM_REG_SIGN_BIT_MASK (0x0004)
#define BOS1921_TRIM_REG_TRIM_REG_PROPAGATE_SIGN(value) (value | 0xFFF8)
#define BOS1921_TRIM_REG_TRIM_REG_MIN_VALUE (-4)
#define BOS1921_TRIM_REG_TRIM_REG_MAX_VALUE (3)

#define BOS1921_TRIM_REG_TRIM_REG_MASK ((uint16_t)0x0007)
#define BOS1921_TRIM_REG_TRIM_OSC_MASK ((uint16_t)0x03F8)
#define BOS1921_TRIM_REG_TRIMRW_MASK ((uint16_t)0xC000)

#define BOS1921_TRIM_REG_TRIM_REG_SHIFT (0)
#define BOS1921_TRIM_REG_TRIM_OSC_SHIFT (3)
#define BOS1921_TRIM_REG_TRIMRW_SHIFT (14)

#define BOS1921_TRIM_REG_WRITE_TRIM_REG(reg, value)                                                                    \
    SET_VALUE(reg, BOS1921_TRIM_REG_TRIM_REG_MASK, BOS1921_TRIM_REG_TRIM_REG_SHIFT, value)
#define BOS1921_TRIM_REG_WRITE_TRIM_OSC(reg, value)                                                                    \
    SET_VALUE(reg, BOS1921_TRIM_REG_TRIM_OSC_MASK, BOS1921_TRIM_REG_TRIM_OSC_SHIFT, value)
#define BOS1921_TRIM_REG_WRITE_TRIMRW(reg, value)                                                                      \
    SET_VALUE(reg, BOS1921_TRIM_REG_TRIMRW_MASK, BOS1921_TRIM_REG_TRIMRW_SHIFT, value)

#define BOS1921_TRIM_REG_READ_TRIM_REG(reg)                                                                            \
    GET_VALUE(reg, BOS1921_TRIM_REG_TRIM_REG_MASK, BOS1921_TRIM_REG_TRIM_REG_SHIFT)
#define BOS1921_TRIM_REG_READ_TRIM_OSC(reg)                                                                            \
    GET_VALUE(reg, BOS1921_TRIM_REG_TRIM_OSC_MASK, BOS1921_TRIM_REG_TRIM_OSC_SHIFT)
#define BOS1921_TRIM_REG_READ_TRIMRW(reg) GET_VALUE(reg, BOS1921_TRIM_REG_TRIMRW_MASK, BOS1921_TRIM_REG_TRIMRW_SHIFT)

//***********************************************
//		COMM register - address 0x0A
//***********************************************

#define BOS1921_COMM_REG_RDADDR_MASK ((uint16_t)0x001F)
#define BOS1921_COMM_REG_TOUT_MASK ((uint16_t)0x0020)
#define BOS1921_COMM_REG_GPIODIR_MASK ((uint16_t)0x0040)
#define BOS1921_COMM_REG_GPIOSEL_MASK ((uint16_t)0x0380)
#define BOS1921_COMM_REG_OD_MASK ((uint16_t)0x0400)
#define BOS1921_COMM_REG_STR_MASK ((uint16_t)0x0800)
#define BOS1921_COMM_REG_RDAI_MASK ((uint16_t)0x1000)

#define BOS1921_COMM_REG_RDADDR_SHIFT (0)
#define BOS1921_COMM_REG_TOUT_SHIFT (5)
#define BOS1921_COMM_REG_GPIODIR_SHIFT (6)
#define BOS1921_COMM_REG_GPIOSEL_SHIFT (7)
#define BOS1921_COMM_REG_OD_SHIFT (10)
#define BOS1921_COMM_REG_STR_SHIFT (11)
#define BOS1921_COMM_REG_RDAI_SHIFT (12)

#define BOS1921_COMM_REG_GPIODIR_OUTPUT (0)
#define BOS1921_COMM_REG_GPIODIR_INPUT (1)

#define BOS1921_COMM_REG_OD_OPEN_DRAIN (0)
#define BOS1921_COMM_REG_OD_PUSH_PULL (1)

#define BOS1921_COMM_REG_WRITE_RDADDR(reg, value)                                                                      \
    SET_VALUE(reg, BOS1921_COMM_REG_RDADDR_MASK, BOS1921_COMM_REG_RDADDR_SHIFT, value)
#define BOS1921_COMM_REG_WRITE_TOUT(reg, value)                                                                        \
    SET_VALUE(reg, BOS1921_COMM_REG_TOUT_MASK, BOS1921_COMM_REG_TOUT_SHIFT, value)
#define BOS1921_COMM_REG_WRITE_GPIODIR(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_COMM_REG_GPIODIR_MASK, BOS1921_COMM_REG_GPIODIR_SHIFT, value)
#define BOS1921_COMM_REG_WRITE_GPIOSEL(reg, value)                                                                     \
    SET_VALUE(reg, BOS1921_COMM_REG_GPIOSEL_MASK, BOS1921_COMM_REG_GPIOSEL_SHIFT, value)
#define BOS1921_COMM_REG_WRITE_OD(reg, value) SET_VALUE(reg, BOS1921_COMM_REG_OD_MASK, BOS1921_COMM_REG_OD_SHIFT, value)
#define BOS1921_COMM_REG_WRITE_STR(reg, value)                                                                         \
    SET_VALUE(reg, BOS1921_COMM_REG_STR_MASK, BOS1921_COMM_REG_STR_SHIFT, value)
#define BOS1921_COMM_REG_WRITE_RDAI(reg, value)                                                                        \
    SET_VALUE(reg, BOS1921_COMM_REG_RDAI_MASK, BOS1921_COMM_REG_RDAI_SHIFT, value)

#define BOS1921_COMM_REG_READ_RDADDR(reg) GET_VALUE(reg, BOS1921_COMM_REG_RDADDR_MASK, BOS1921_COMM_REG_RDADDR_SHIFT)
#define BOS1921_COMM_REG_READ_TOUT(reg) GET_VALUE(reg, BOS1921_COMM_REG_TOUT_MASK, BOS1921_COMM_REG_TOUT_SHIFT)
#define BOS1921_COMM_REG_READ_GPIODIR(reg) GET_VALUE(reg, BOS1921_COMM_REG_GPIODIR_MASK, BOS1921_COMM_REG_GPIODIR_SHIFT)
#define BOS1921_COMM_REG_READ_GPIOSEL(reg) GET_VALUE(reg, BOS1921_COMM_REG_GPIOSEL_MASK, BOS1921_COMM_REG_GPIOSEL_SHIFT)
#define BOS1921_COMM_REG_READ_OD(reg) GET_VALUE(reg, BOS1921_COMM_REG_OD_MASK, BOS1921_COMM_REG_OD_SHIFT)
#define BOS1921_COMM_REG_READ_STR(reg) GET_VALUE(reg, BOS1921_COMM_REG_STR_MASK, BOS1921_COMM_REG_STR_SHIFT)
#define BOS1921_COMM_REG_READ_RDAI(reg) GET_VALUE(reg, BOS1921_COMM_REG_RDAI_MASK, BOS1921_COMM_REG_RDAI_SHIFT)

//***********************************************
//		VFEEDBACK register - address 0x0F
//***********************************************
#define BOS1921_VFEEDBACK_REG_VFEEDBACK_MASK (0x3FF)
#define BOS1921_VFEEDBACK_REG_STATE_MASK (0xC00)

#define BOS1921_VFEEDBACK_REG_VFEEDBACK_SHIFT (0)
#define BOS1921_VFEEDBACK_REG_STATE_SHIFT (10)

#define BOS1921_VFEEDBACK_REG_READ_VFEEDBACK(reg)                                                                      \
    GET_VALUE(reg, BOS1921_VFEEDBACK_REG_VFEEDBACK_MASK, BOS1921_VFEEDBACK_REG_VFEEDBACK_SHIFT)
#define BOS1921_VFEEDBACK_REG_READ_STATE(reg)                                                                          \
    GET_VALUE(reg, BOS1921_VFEEDBACK_REG_STATE_MASK, BOS1921_VFEEDBACK_REG_STATE_SHIFT)

//***********************************************
//		IC_STATUS register - address 0x10
//***********************************************
#define BOS1921_IC_STATUS_REG_PLAYST_MASK ((uint16_t)0x0001)
#define BOS1921_IC_STATUS_REG_FULL_MASK ((uint16_t)0x0002)
#define BOS1921_IC_STATUS_REG_SC_MASK ((uint16_t)0x0004)
#define BOS1921_IC_STATUS_REG_UVLO_MASK ((uint16_t)0x0008)
#define BOS1921_IC_STATUS_REG_IDAC_MASK ((uint16_t)0x0010)
#define BOS1921_IC_STATUS_REG_MXPWR_MASK ((uint16_t)0x0020)
#define BOS1921_IC_STATUS_REG_OVT_MASK ((uint16_t)0x0040)
#define BOS1921_IC_STATUS_REG_OVV_MASK ((uint16_t)0x0080)
#define BOS1921_IC_STATUS_REG_STATE_MASK ((uint16_t)0x0300)

#define BOS1921_IC_STATUS_REG_PLAYST_SHIFT (0)
#define BOS1921_IC_STATUS_REG_FULL_SHIFT (1)
#define BOS1921_IC_STATUS_REG_SC_SHIFT (2)
#define BOS1921_IC_STATUS_REG_UVLO_SHIFT (3)
#define BOS1921_IC_STATUS_REG_IDAC_SHIFT (4)
#define BOS1921_IC_STATUS_REG_MXPWR_SHIFT (5)
#define BOS1921_IC_STATUS_REG_OVT_SHIFT (6)
#define BOS1921_IC_STATUS_REG_OVV_SHIFT (7)
#define BOS1921_IC_STATUS_REG_STATE_SHIFT (8)

#define BOS1921_IC_STATUS_REG_READ_PLAYST(reg)                                                                         \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_PLAYST_MASK, BOS1921_IC_STATUS_REG_PLAYST_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_FULL(reg)                                                                           \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_FULL_MASK, BOS1921_IC_STATUS_REG_FULL_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_SC(reg) GET_VALUE(reg, BOS1921_IC_STATUS_REG_SC_MASK, BOS1921_IC_STATUS_REG_SC_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_UVLO(reg)                                                                           \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_UVLO_MASK, BOS1921_IC_STATUS_REG_UVLO_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_IDAC(reg)                                                                           \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_IDAC_MASK, BOS1921_IC_STATUS_REG_IDAC_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_MXPWR(reg)                                                                          \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_MXPWR_MASK, BOS1921_IC_STATUS_REG_MXPWR_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_OVT(reg)                                                                            \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_OVT_MASK, BOS1921_IC_STATUS_REG_OVT_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_OVV(reg)                                                                            \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_OVV_MASK, BOS1921_IC_STATUS_REG_OVV_SHIFT)
#define BOS1921_IC_STATUS_REG_READ_STATE(reg)                                                                          \
    GET_VALUE(reg, BOS1921_IC_STATUS_REG_STATE_MASK, BOS1921_IC_STATUS_REG_STATE_SHIFT)

//***********************************************
//		FIFO_STATE register - address 0x11
//***********************************************
#define BOS1921_FIFO_STATE_REG_FIFO_SPACE_MASK ((uint16_t)0x03FF)
#define BOS1921_FIFO_STATE_REG_EMPTY_MASK ((uint16_t)0x0400)
#define BOS1921_FIFO_STATE_REG_FULL_MASK ((uint16_t)0x0800)
#define BOS1921_FIFO_STATE_REG_ERROR_MASK ((uint16_t)0x1000)

#define BOS1921_FIFO_STATE_REG_FIFO_SPACE_SHIFT (0)
#define BOS1921_FIFO_STATE_REG_EMPTY_SHIFT (10)
#define BOS1921_FIFO_STATE_REG_FULL_SHIFT (11)
#define BOS1921_FIFO_STATE_REG_ERROR_SHIFT (12)

#define BOS1921_FIFO_STATE_REG_READ_FIFO_SPACE(reg)                                                                    \
    GET_VALUE(reg, BOS1921_FIFO_STATE_REG_FIFO_SPACE_MASK, BOS1921_FIFO_STATE_REG_FIFO_SPACE_SHIFT)
#define BOS1921_FIFO_STATE_REG_READ_EMPTY(reg)                                                                         \
    GET_VALUE(reg, BOS1921_FIFO_STATE_REG_EMPTY_MASK, BOS1921_FIFO_STATE_REG_EMPTY_SHIFT)
#define BOS1921_FIFO_STATE_REG_READ_FULL(reg)                                                                          \
    GET_VALUE(reg, BOS1921_FIFO_STATE_REG_FULL_MASK, BOS1921_FIFO_STATE_REG_FULL_SHIFT)
#define BOS1921_FIFO_STATE_REG_READ_ERROR(reg)                                                                         \
    GET_VALUE(reg, BOS1921_FIFO_STATE_REG_ERROR_MASK, BOS1921_FIFO_STATE_REG_ERROR_SHIFT)

//***********************************************
//		SENSE_VALUE register - address 0x18
//***********************************************
#define BOS1921_SENSE_VALUE_REG_SENSE_VALUE_MASK ((uint16_t)0x0FFF)
#define BOS1921_SENSE_VALUE_REG_SENS_FLAG_MASK ((uint16_t)0x1000)
#define BOS1921_SENSE_VALUE_REG_GAIN_MASK ((uint16_t)0x2000)
#define BOS1921_SENSE_VALUE_REG_SENSE_MASK ((uint16_t)0x4000)
#define BOS1921_SENSE_VALUE_REG_POL_SENS_MASK ((uint16_t)0x8000)

#define BOS1921_SENSE_VALUE_REG_SENSE_VALUE_SHIFT (0)
#define BOS1921_SENSE_VALUE_REG_SENS_FLAG_SHIFT (12)
#define BOS1921_SENSE_VALUE_REG_GAIN_SHIFT (13)
#define BOS1921_SENSE_VALUE_REG_SENSE_SHIFT (14)
#define BOS1921_SENSE_VALUE_REG_POL_SENS_SHIFT (15)

#define BOS1921_SENSE_VALUE_REG_READ_SENSE_VALUE(reg)                                                                  \
    GET_VALUE(reg, BOS1921_SENSE_VALUE_REG_SENSE_VALUE_MASK, BOS1921_SENSE_VALUE_REG_SENSE_VALUE_SHIFT)
#define BOS1921_SENSE_VALUE_REG_READ_SENS_FLAG(reg)                                                                    \
    GET_VALUE(reg, BOS1921_SENSE_VALUE_REG_SENS_FLAG_MASK, BOS1921_SENSE_VALUE_REG_SENS_FLAG_SHIFT)
#define BOS1921_SENSE_VALUE_REG_READ_GAIN(reg)                                                                         \
    GET_VALUE(reg, BOS1921_SENSE_VALUE_REG_GAIN_MASK, BOS1921_SENSE_VALUE_REG_GAIN_SHIFT)
#define BOS1921_SENSE_VALUE_REG_READ_SENSE(reg)                                                                        \
    GET_VALUE(reg, BOS1921_SENSE_VALUE_REG_SENSE_MASK, BOS1921_SENSE_VALUE_REG_SENSE_SHIFT)
#define BOS1921_SENSE_VALUE_REG_READ_POL_SENS(reg)                                                                     \
    GET_VALUE(reg, BOS1921_SENSE_VALUE_REG_POL_SENS_MASK, BOS1921_SENSE_VALUE_REG_POL_SENS_SHIFT)

//***********************************************
//		OFFSET_GAIN1 register - address 0x1B
//***********************************************
#define BOS1921_OFFSET_GAIN1_DAC_HS_MASK (0xFC00)
#define BOS1921_OFFSET_GAIN1_OFFSET_GAIN_MASK (0x03FF)

#define BOS1921_OFFSET_GAIN1_DAC_HS_SHIFT (10)
#define BOS1921_OFFSET_GAIN1_OFFSET_GAIN_SHIFT (0)

#define BOS1921_OFFSET_GAIN1_DAC_HS(reg)                                                                               \
    GET_VALUE(reg, BOS1921_OFFSET_GAIN1_DAC_HS_MASK, BOS1921_OFFSET_GAIN1_DAC_HS_SHIFT)
#define BOS1921_OFFSET_GAIN1_OFFSET_GAIN(reg)                                                                          \
    GET_VALUE(reg, BOS1921_OFFSET_GAIN1_OFFSET_GAIN_MASK, BOS1921_OFFSET_GAIN1_OFFSET_GAIN_SHIFT)

//***********************************************
//		OFFSET_GAIN0 register - address 0x1C
//***********************************************
#define BOS1921_OFFSET_GAIN0_DAC_HS_MASK (0xFC00)
#define BOS1921_OFFSET_GAIN0_OFFSET_GAIN_MASK (0x03FF)

#define BOS1921_OFFSET_GAIN0_DAC_HS_SHIFT (10)
#define BOS1921_OFFSET_GAIN0_OFFSET_GAIN_SHIFT (0)

#define BOS1921_OFFSET_GAIN0_DAC_HS(reg)                                                                               \
    GET_VALUE(reg, BOS1921_OFFSET_GAIN0_DAC_HS_MASK, BOS1921_OFFSET_GAIN0_DAC_HS_SHIFT)
#define BOS1921_OFFSET_GAIN0_OFFSET_GAIN(reg)                                                                          \
    GET_VALUE(reg, BOS1921_OFFSET_GAIN0_OFFSET_GAIN_MASK, BOS1921_OFFSET_GAIN0_OFFSET_GAIN_SHIFT)

//***********************************************
//		RAM_DATA register - address 0x1D
//***********************************************
#define BOS1921_RAM_DATA_REG_RAM_DATA_MASK (0xFFFF)

#define BOS1921_RAM_DATA_REG_RAM_DATA_SHIFT (0)

#define BOS1921_RAM_DATA_REG_READ_RAM_DATA(reg)                                                                        \
    GET_VALUE(reg, BOS1921_RAM_DATA_REG_RAM_DATA_MASK, BOS1921_RAM_DATA_REG_RAM_DATA_SHIFT)

//***********************************************
//		CHIP_ID register - address 0x1E
//***********************************************
#define BOS1921_CHIP_ID_REG_CHIP_ID_MASK ((uint16_t)0x0FFF)
#define BOS1921_CHIP_ID_REG_CHIP_REV_MASK ((uint16_t)0xF000)

#define BOS1921_CHIP_ID_REG_CHIP_ID_SHIFT (0)
#define BOS1921_CHIP_ID_REG_CHIP_REV_SHIFT (12)

#define BOS1921_CHIP_ID_REG_READ_CHIP_ID(reg)                                                                          \
    GET_VALUE(reg, BOS1921_CHIP_ID_REG_CHIP_ID_MASK, BOS1921_CHIP_ID_REG_CHIP_ID_SHIFT)
#define BOS1921_CHIP_ID_REG_READ_CHIP_REV(reg)                                                                         \
    GET_VALUE(reg, BOS1921_CHIP_ID_REG_CHIP_REV_MASK, BOS1921_CHIP_ID_REG_CHIP_REV_SHIFT)

//***********************************************
//		INT_STATUS register - address 0x1F
//***********************************************
#define BOS1921_INT_STATUS_REG_IS_ERR_MASK ((uint16_t)0x0001)
#define BOS1921_INT_STATUS_REG_IS_MAXP_MASK ((uint16_t)0x0002)
#define BOS1921_INT_STATUS_REG_IS_PLAY_MASK ((uint16_t)0x0004)
#define BOS1921_INT_STATUS_REG_IS_SENSF_MASK ((uint16_t)0x0008)
#define BOS1921_INT_STATUS_REG_IS_MXERR_MASK ((uint16_t)0x0010)
#define BOS1921_INT_STATUS_REG_IS_STCHG_MASK ((uint16_t)0x0020)
#define BOS1921_INT_STATUS_REG_IS_FHE_MASK ((uint16_t)0x0040)

#define BOS1921_INT_STATUS_REG_IS_ERR_SHIFT (0)
#define BOS1921_INT_STATUS_REG_IS_MAXP_SHIFT (1)
#define BOS1921_INT_STATUS_REG_IS_PLAY_SHIFT (2)
#define BOS1921_INT_STATUS_REG_IS_SENSF_SHIFT (3)
#define BOS1921_INT_STATUS_REG_IS_MXERR_SHIFT (4)
#define BOS1921_INT_STATUS_REG_IS_STCHG_SHIFT (5)
#define BOS1921_INT_STATUS_REG_IS_FHE_SHIFT (6)

#define BOS1921_INT_STATUS_REG_READ_IS_ERR(reg)                                                                        \
    GET_VALUE(reg, BOS1921_INT_STATUS_REG_IS_ERR_MASK, BOS1921_INT_STATUS_REG_IS_ERR_SHIFT)
#define BOS1921_INT_STATUS_REG_READ_IS_MAXP(reg)                                                                       \
    GET_VALUE(reg, BOS1921_INT_STATUS_REG_IS_MAXP_MASK, BOS1921_INT_STATUS_REG_IS_MAXP_SHIFT)
#define BOS1921_INT_STATUS_REG_READ_IS_PLAY(reg)                                                                       \
    GET_VALUE(reg, BOS1921_INT_STATUS_REG_IS_PLAY_MASK, BOS1921_INT_STATUS_REG_IS_PLAY_SHIFT)
#define BOS1921_INT_STATUS_REG_READ_IS_SENSF(reg)                                                                      \
    GET_VALUE(reg, BOS1921_INT_STATUS_REG_IS_SENSF_MASK, BOS1921_INT_STATUS_REG_IS_SENSF_SHIFT)
#define BOS1921_INT_STATUS_REG_READ_IS_MXERR(reg)                                                                      \
    GET_VALUE(reg, BOS1921_INT_STATUS_REG_IS_MXERR_MASK, BOS1921_INT_STATUS_REG_IS_MXERR_SHIFT)
#define BOS1921_INT_STATUS_REG_READ_IS_STCHG(reg)                                                                      \
    GET_VALUE(reg, BOS1921_INT_STATUS_REG_IS_STCHG_MASK, BOS1921_INT_STATUS_REG_IS_STCHG_SHIFT)
#define BOS1921_INT_STATUS_REG_READ_IS_FHE(reg)                                                                        \
    GET_VALUE(reg, BOS1921_INT_STATUS_REG_IS_FHE_MASK, BOS1921_INT_STATUS_REG_IS_FHE_SHIFT)
