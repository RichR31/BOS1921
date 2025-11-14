#pragma once

#include <stdint.h>

typedef enum
{
    BOS1921_ADDRESS_REFERENCE_REG = 0x0000,
    BOS1921_ADDRESS_ION_BL_REG = 0x0001,
    BOS1921_ADDRESS_DEADTIME_REG = 0x0002,
    BOS1921_ADDRESS_KP_REG = 0x0003,
    BOS1921_ADDRESS_KPA_KI_REG = 0x0004,
    BOS1921_ADDRESS_CONFIG_REG = 0x0005,
    BOS1921_ADDRESS_PARCAP_REG = 0x0006,
    BOS1921_ADDRESS_SUP_RISE_REG = 0x0007,
    BOS1921_ADDRESS_INT_ENABLE_REG = 0x0008,
    BOS1921_ADDRESS_SENSING_REG = 0x0009,
    BOS1921_ADDRESS_TRIM_REG = 0x000A,
    BOS1921_ADDRESS_COMM_REG = 0x000B,
    BOS1921_ADDRESS_VFEEDBACK_REG = 0x000F,
    BOS1921_ADDRESS_IC_STATUS_REG = 0x0010,
    BOS1921_ADDRESS_FIFO_STATE_REG = 0x0011,
    BOS1921_ADDRESS_SENSE_VALUE_REG = 0x0018,
    BOS1921_ADDRESS_RAM_DATA_REG = 0x001B,
    BOS1921_OFFSET_GAIN1 = 0x001C,
    BOS1921_OFFSET_GAIN0 = 0x001D,
    BOS1921_ADDRESS_CHIP_ID_REG = 0x001E,
    BOS1921_ADDRESS_INT_STATUS_REG = 0x001F,
} RegisterAddress;

typedef struct
{
    RegisterAddress address;
    uint8_t pos;
    uint8_t size;
} RegisterFieldDefinition;

typedef struct
{
    ///////// REFERENCE - (0x00) /////////
    RegisterFieldDefinition DATA;

    ///////// ION_BL - (0x01) /////////
    RegisterFieldDefinition I_ON_SCALE;
    RegisterFieldDefinition SB;
    RegisterFieldDefinition FSWMAX;

    ///////// DEADTIME - (0x02) /////////
    RegisterFieldDefinition DLS;
    RegisterFieldDefinition DHS;

    ///////// KP - (0x03) /////////
    RegisterFieldDefinition KP;
    RegisterFieldDefinition XTRIGR;
    RegisterFieldDefinition XTRIGF;

    ///////// KPA_KI - (0x04) /////////
    RegisterFieldDefinition KPA;
    RegisterFieldDefinition KIBASE;

    ///////// CONFIG - (0x05) /////////
    RegisterFieldDefinition PLAY_SRATE;
    RegisterFieldDefinition DS;
    RegisterFieldDefinition OE;
    RegisterFieldDefinition POL_SENS;
    RegisterFieldDefinition RST;
    RegisterFieldDefinition SYNC;
    RegisterFieldDefinition RET;
    RegisterFieldDefinition PLAY_MODE;
    RegisterFieldDefinition GAIND;
    RegisterFieldDefinition GAINS;
    RegisterFieldDefinition CONFIG_SENSE;
    RegisterFieldDefinition AUTO;
    RegisterFieldDefinition ONCOMP;

    ///////// PARCAP - (0x06) /////////
    RegisterFieldDefinition PARCAP;
    RegisterFieldDefinition UPI;
    RegisterFieldDefinition CCM;

    ///////// SUP_RISE - (0x07) /////////
    RegisterFieldDefinition TI_RISE;
    RegisterFieldDefinition VDD;
    RegisterFieldDefinition LP;
    RegisterFieldDefinition I2C_ADDR;

    ///////// INT_ENABLE - (0x08) /////////
    RegisterFieldDefinition IE_ERR;
    RegisterFieldDefinition IE_MAXP;
    RegisterFieldDefinition IE_PLAY;
    RegisterFieldDefinition IE_SENSF;
    RegisterFieldDefinition IE_MXERR;
    RegisterFieldDefinition IE_STCHG;
    RegisterFieldDefinition IE_FHE;

    ///////// SENSING - (0x09) /////////
    RegisterFieldDefinition STHRESH;
    RegisterFieldDefinition REP;
    RegisterFieldDefinition SIGN;

    ///////// TRIM - (0x0A) /////////
    RegisterFieldDefinition TRIM_REG;
    RegisterFieldDefinition TRIM_OSC;
    RegisterFieldDefinition TRIMRW;

    ///////// COMM - (0x0B) /////////
    RegisterFieldDefinition RDADDR;
    RegisterFieldDefinition TOUT;
    RegisterFieldDefinition GPIODIR;
    RegisterFieldDefinition GPIOSEL;
    RegisterFieldDefinition OD;
    RegisterFieldDefinition STR;
    RegisterFieldDefinition RDAI;

    ///////// IC_STATUS - (0x10) /////////
    RegisterFieldDefinition PLAYST;
    RegisterFieldDefinition IC_STATUS_FULL;
    RegisterFieldDefinition SC;
    RegisterFieldDefinition UVLO;
    RegisterFieldDefinition IDAC;
    RegisterFieldDefinition MXPWR;
    RegisterFieldDefinition OVT;
    RegisterFieldDefinition OVV;
    RegisterFieldDefinition STATE;

    ///////// FIFO_STATE - (0x11) /////////
    RegisterFieldDefinition FIFO_SPACE;
    RegisterFieldDefinition EMPTY;
    RegisterFieldDefinition FIFO_STATE_FULL;
    RegisterFieldDefinition ERROR;

    ///////// SENSE_VALUE - (0x18) /////////
    RegisterFieldDefinition SENSE_VALUE;
    RegisterFieldDefinition SENS_FLAG;
    RegisterFieldDefinition GAIN;
    RegisterFieldDefinition SENSE_VALUE_SENSE;
    RegisterFieldDefinition POL_SENSE;

    ///////// RAM_DATA - (0x1B) /////////
    RegisterFieldDefinition RAM_DATA;

    ///////// CHIP_ID - (0x1E) /////////
    RegisterFieldDefinition CHIP_ID;
    RegisterFieldDefinition CHIP_REV;

    ///////// INT_STATUS - (0x1F) /////////
    RegisterFieldDefinition IS_ERR;
    RegisterFieldDefinition IS_MAXP;
    RegisterFieldDefinition IS_PLAY;
    RegisterFieldDefinition IS_SENSF;
    RegisterFieldDefinition IS_MXERR;
    RegisterFieldDefinition IS_STCHG;
    RegisterFieldDefinition IS_FHE;
} BOS1921RegistersFields;


extern const BOS1921RegistersFields bos1921RegistersFields;
