/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "dataContext.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef DataCtx DataReaderCtx;

#define INIT_READER_CTX(NAME, BUFFER, BUFFER_LEN) DataReaderCtx NAME;           \
                              DataReaderCtx* NAME##Ptr = &(NAME);                 \
                              do                                                \
                              {                                                 \
                                  dataReaderInitCtx(NAME##Ptr, BUFFER, BUFFER_LEN); \
                              }                                                 \
                              while(false)

#define RETURN_FALSE_IF_NOT_EMPTY(READER_CTX, LEN)                \
                     do                                           \
                     {                                            \
                         if(!dataReaderIsEmpty(&(READER_CTX)))      \
                         {                                        \
                             return false;                        \
                         }                                        \
                     }                                            \
                     while(false)

bool dataReaderInitCtx(DataReaderCtx* ctx, const uint8_t* data, size_t len);

bool dataReaderSkip(DataReaderCtx* ctx, size_t len);

bool dataReaderReadBool(DataReaderCtx* ctx, bool* dest);

bool dataReaderReadUint8(DataReaderCtx* ctx, uint8_t* dest);

bool dataReaderReadInt8(DataReaderCtx* ctx, int8_t* dest);

bool dataReaderReadUint16(DataReaderCtx* ctx, uint16_t* dest);

bool dataReaderReadInt16(DataReaderCtx* ctx, int16_t* dest);

bool dataReaderReadUint32(DataReaderCtx* ctx, uint32_t* dest);

bool dataReaderReadInt32(DataReaderCtx* ctx, int32_t* dest);

bool dataReaderReadString(DataReaderCtx* ctx, char* dest, size_t maxLen);

bool dataReaderReadData(DataReaderCtx* ctx, void* dest, size_t maxLen);

bool dataReaderReadArraySize(DataReaderCtx* ctx, size_t* arraySize);

size_t dataReaderGetSizeRemaining(DataReaderCtx* ctx);

bool dataReaderIsEmpty(DataReaderCtx* ctx);

bool dataReaderIsSuccess(DataReaderCtx* ctx);

bool dataReaderSetEndianness(DataReaderCtx* ctx, ReaderEndianness endianness);

bool dataReaderSetReadLocation(DataReaderCtx* ctx, ReaderReadLocation readLocation);

#ifdef __cplusplus
}
#endif
