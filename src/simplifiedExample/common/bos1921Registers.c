#include "bos1921Registers.h"

const BOS1921RegistersFields bos1921RegistersFields =
{
    ///////// REFERENCE - (0x00) /////////
    .DATA = {.address = BOS1921_ADDRESS_REFERENCE_REG, .pos = 0, .size = 16},


    ///////// ION_BL - (0x01) /////////
    .I_ON_SCALE = {.address = BOS1921_ADDRESS_ION_BL_REG, .pos = 0, .size = 8},
    .SB = {.address = BOS1921_ADDRESS_ION_BL_REG, .pos = 8, .size = 2},
    .FSWMAX = {.address = BOS1921_ADDRESS_ION_BL_REG, .pos = 10, .size = 2},

    ///////// DEADTIME - (0x02) /////////
    .DLS = {.address = BOS1921_ADDRESS_DEADTIME_REG, .pos = 0, .size = 5},
    .DHS = {.address = BOS1921_ADDRESS_DEADTIME_REG, .pos = 5, .size = 7},

    ///////// KP - (0x03) /////////
    .KP = {.address = BOS1921_ADDRESS_KP_REG, .pos = 0, .size = 11},
    .XTRIGR = {.address = BOS1921_ADDRESS_KP_REG, .pos = 11, .size = 1},
    .XTRIGF = {.address = BOS1921_ADDRESS_KP_REG, .pos = 12, .size = 1},


    ///////// KPA_KI - (0x04) /////////
    .KPA = {.address = BOS1921_ADDRESS_KPA_KI_REG, .pos = 0, .size = 8},
    .KIBASE = {.address = BOS1921_ADDRESS_KPA_KI_REG, .pos = 8, .size = 4},


    ///////// CONFIG - (0x05) /////////
    .PLAY_SRATE = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 0, .size = 3},
    .DS = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 3, .size = 1},
    .OE = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 4, .size = 1},
    .POL_SENS = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 5, .size = 1},
    .RST = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 6, .size = 1},
    .SYNC = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 7, .size = 1},
    .RET = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 8, .size = 1},
    .PLAY_MODE = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 9, .size = 2},
    .GAIND = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 11, .size = 1},
    .GAINS = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 12, .size = 1},
    .CONFIG_SENSE = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 13, .size = 1},
    .AUTO = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 14, .size = 1},
    .ONCOMP = {.address = BOS1921_ADDRESS_CONFIG_REG, .pos = 15, .size = 1},

    ///////// PARCAP - (0x06) /////////
    .PARCAP = {.address = BOS1921_ADDRESS_PARCAP_REG, .pos = 0, .size = 8},
    .UPI = {.address = BOS1921_ADDRESS_PARCAP_REG, .pos = 9, .size = 1},
    .CCM = {.address = BOS1921_ADDRESS_PARCAP_REG, .pos = 10, .size = 1},

    ///////// SUP_RISE - (0x07) /////////
    .TI_RISE = {.address = BOS1921_ADDRESS_SUP_RISE_REG, .pos = 0, .size = 6},
    .VDD = {.address = BOS1921_ADDRESS_SUP_RISE_REG, .pos = 6, .size = 5},
    .LP = {.address = BOS1921_ADDRESS_SUP_RISE_REG, .pos = 11, .size = 1},
    .I2C_ADDR = {.address = BOS1921_ADDRESS_SUP_RISE_REG, .pos = 12, .size = 4},

    ///////// INT_ENABLE - (0x08) /////////
    .IE_ERR = {.address = BOS1921_ADDRESS_INT_ENABLE_REG, .pos = 0, .size = 1},
    .IE_MAXP = {.address = BOS1921_ADDRESS_INT_ENABLE_REG, .pos = 1, .size = 1},
    .IE_PLAY = {.address = BOS1921_ADDRESS_INT_ENABLE_REG, .pos = 2, .size = 1},
    .IE_SENSF = {.address = BOS1921_ADDRESS_INT_ENABLE_REG, .pos = 3, .size = 1},
    .IE_MXERR = {.address = BOS1921_ADDRESS_INT_ENABLE_REG, .pos = 4, .size = 1},
    .IE_STCHG = {.address = BOS1921_ADDRESS_INT_ENABLE_REG, .pos = 5, .size = 1},
    .IE_FHE = {.address = BOS1921_ADDRESS_INT_ENABLE_REG, .pos = 6, .size = 1},

    ///////// SENSING - (0x09) /////////
    .STHRESH = {.address = BOS1921_ADDRESS_SENSING_REG, .pos = 0, .size = 12},
    .REP = {.address = BOS1921_ADDRESS_SENSING_REG, .pos = 12, .size = 3},
    .SIGN = {.address = BOS1921_ADDRESS_SENSING_REG, .pos = 15, .size = 1},

    ///////// TRIM - (0x0A) /////////
    .TRIM_REG = {.address = BOS1921_ADDRESS_TRIM_REG, .pos = 0, .size = 3},
    .TRIM_OSC = {.address = BOS1921_ADDRESS_TRIM_REG, .pos = 3, .size = 7},
    .TRIMRW = {.address = BOS1921_ADDRESS_TRIM_REG, .pos = 14, .size = 2},

    ///////// COMM - (0x0B) /////////
    .RDADDR = {.address = BOS1921_ADDRESS_COMM_REG, .pos = 0, .size = 5},
    .TOUT = {.address = BOS1921_ADDRESS_COMM_REG, .pos = 5, .size = 1},
    .GPIODIR = {.address = BOS1921_ADDRESS_COMM_REG, .pos = 6, .size = 1},
    .GPIOSEL = {.address = BOS1921_ADDRESS_COMM_REG, .pos = 7, .size = 3},
    .OD = {.address = BOS1921_ADDRESS_COMM_REG, .pos = 10, .size = 1},
    .STR = {.address = BOS1921_ADDRESS_COMM_REG, .pos = 11, .size = 1},
    .RDAI = {.address = BOS1921_ADDRESS_COMM_REG, .pos = 12, .size = 1},

    ///////// IC_STATUS - (0x10) /////////
    .PLAYST = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 0, .size = 1},
    .IC_STATUS_FULL = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 1, .size = 1},
    .SC = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 2, .size = 1},
    .UVLO = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 3, .size = 1},
    .IDAC = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 4, .size = 1},
    .MXPWR = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 5, .size = 1},
    .OVT = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 6, .size = 1},
    .OVV = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 7, .size = 1},
    .STATE = {.address = BOS1921_ADDRESS_IC_STATUS_REG, .pos = 8, .size = 2},

    ///////// FIFO_STATE - (0x11) /////////
    .FIFO_SPACE = {.address = BOS1921_ADDRESS_FIFO_STATE_REG, .pos = 0, .size = 10},
    .EMPTY = {.address = BOS1921_ADDRESS_FIFO_STATE_REG, .pos = 10, .size = 1},
    .FIFO_STATE_FULL = {.address = BOS1921_ADDRESS_FIFO_STATE_REG, .pos = 11, .size = 1},
    .ERROR = {.address = BOS1921_ADDRESS_FIFO_STATE_REG, .pos = 12, .size = 1},

    ///////// SENSE_VALUE - (0x18) /////////
    .SENSE_VALUE = {.address = BOS1921_ADDRESS_SENSE_VALUE_REG, .pos = 0, .size = 12},
    .SENS_FLAG = {.address = BOS1921_ADDRESS_SENSE_VALUE_REG, .pos = 12, .size = 1},
    .GAIN = {.address = BOS1921_ADDRESS_SENSE_VALUE_REG, .pos = 13, .size = 1},
    .SENSE_VALUE_SENSE = {.address = BOS1921_ADDRESS_SENSE_VALUE_REG, .pos = 14, .size = 1},
    .POL_SENSE = {.address = BOS1921_ADDRESS_SENSE_VALUE_REG, .pos = 15, .size = 1},

    ///////// RAM_DATA - (0x1B) /////////
    .RAM_DATA = {.address = BOS1921_ADDRESS_RAM_DATA_REG, .pos = 0, .size = 16},

    ///////// CHIP_ID - (0x1E) /////////
    .CHIP_ID = {.address = BOS1921_ADDRESS_CHIP_ID_REG, .pos = 0, .size = 12},
    .CHIP_REV = {.address = BOS1921_ADDRESS_CHIP_ID_REG, .pos = 12, .size = 4},

    ///////// INT_STATUS - (0x1F) /////////
    .IS_ERR = {.address = BOS1921_ADDRESS_INT_STATUS_REG, .pos = 0, .size = 1},
    .IS_MAXP = {.address = BOS1921_ADDRESS_INT_STATUS_REG, .pos = 1, .size = 1},
    .IS_PLAY = {.address = BOS1921_ADDRESS_INT_STATUS_REG, .pos = 2, .size = 1},
    .IS_SENSF = {.address = BOS1921_ADDRESS_INT_STATUS_REG, .pos = 3, .size = 1},
    .IS_MXERR = {.address = BOS1921_ADDRESS_INT_STATUS_REG, .pos = 4, .size = 1},
    .IS_STCHG = {.address = BOS1921_ADDRESS_INT_STATUS_REG, .pos = 5, .size = 1},
    .IS_FHE = {.address = BOS1921_ADDRESS_INT_STATUS_REG, .pos = 6, .size = 1},
};
