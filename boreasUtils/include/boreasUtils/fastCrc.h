// Created by Pascal-FrédéricSt-La
#pragma once
#include <stdint.h>
#include <stddef.h>
#define DEFAULT_SEED_CRC16 (0xFFFF)
#ifdef __cplusplus
extern "C" {
#endif
uint16_t fastCRC16(uint16_t crc, const void* c_ptr, size_t len);
#ifdef __cplusplus
}
#endif
