// Created by Pascal Frederic St-Laurent
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct spiStruct Spi;
typedef int32_t (*SpiSend)(const Spi* spi, const void* data, size_t num);
typedef int32_t (*SpiRead)(const Spi* spi, void* data, size_t num);
typedef int32_t (*SpiTransfer)(const Spi* spi, const void* data_out, void* data_in, size_t num);
typedef int32_t (*SpiChipSelect)(const Spi* spi, bool assertCs);

struct spiStruct
{
    SpiSend send;
    SpiRead read;
    SpiTransfer transfer;
    SpiChipSelect cs;
};

bool isSameSpiPeripheral(const Spi* spiA, const Spi* spiB);
