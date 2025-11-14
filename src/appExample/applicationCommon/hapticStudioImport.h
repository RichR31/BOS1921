/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bos1921.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


#define STRING_LENGTH_PER_BYTE (2)

typedef struct
{
    uint16_t* data;
    size_t contentSize;
} FifoBuffer;

typedef struct
{
    uint16_t address;
    uint16_t reg;
    uint16_t mask;
} HSRegister;

typedef struct
{
    const HSRegister* registers;
    size_t nbrRegisters;
} HSHwProfile;

bool hapticStudioImportIsValid(const char* hapticStudioHexString);

size_t hapticStudioImportSizeInWord(const char* hapticStudioHexString);

bool hapticStudioImportToFifo(const char* feedbackString, FifoBuffer* fifoBuffer);

bool hapticStudioImportToBuffer(const char* feedbackString, uint16_t* buffer, size_t bufferSize);

bool hapticStudioImportHwProfile(Bos1921Handle handle, const HSHwProfile* hwProfile);
