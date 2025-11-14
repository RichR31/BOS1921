/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define I3C_7BIT_ADDRESS_MASK (0x7F)

typedef struct
{
    uint64_t expectedBcrDcrPic;
    uint8_t targetId;
    uint8_t staticAddr;
    uint8_t dynamicAddr;
} I3cTargetDescriptor;

/**
 * @typedef I3c driver Instance
 */
typedef struct I3cTargetStruct I3cTarget;
typedef struct I3cControllerStruct I3cController;

/**
 * @brief I3C Discovery
 *
 * @note The function setTargetDescriptors needs to be call before to do a discovery
 *
 * @param[in] controller   I3C controller instance
 *
 * @return true if the discovery complete successfully, false otherwise
 */
typedef bool (*I3cDiscovery)(const I3cController* controller);

/**
 * @brief Set target descriptors used during the discovery process
 *
 * @param[in] controller     I3C controller instance
 * @param[in] descriptors    Array of target descriptors
 * @param[in] nbDescriptors  Number of target descriptors
 */
typedef bool (*I3cSetTargetDescriptors)(const I3cController* controller, const I3cTargetDescriptor* descriptors,
                                        uint8_t nbDescriptors);

/**
 * @brief Get the number of targets discovered
 *
 * @param[in] controller   I3C controller instance
 *
 * @return Number of targets discovered
 */
typedef uint8_t (*I3cGetNbTargets)(const I3cController* controller);

/**
 * @brief Get the target instance
 *
 * @param[in] controller   I3C controller instance
 * @param[in] targetId     Target ID
 *
 * @return I3cTarget instance
 */
typedef I3cTarget* (*I3cGetTarget)(const I3cController* controller, uint8_t targetId);

/**
 * @brief I3C Master Read Primitive.
 * @note This function do a START, a DEVICE ADDRESS with READ, READ DATA and STOP
 *
 * @param[in] i3cTarget         I3C target instance
 * @param[out] data             Buffer for read data
 * @param[in] num               Length to read
 *
 * @return ARM_DRIVER_OK on successful operation, ERRNO on failure
 */
typedef int32_t (*I3cRead)(const I3cTarget* i3cTarget, void* data, size_t num);

/**
 * @brief I3C Master Write Primitive
 * @note This function do a START, a DEVICE ADDRESS with WRITE, WRITE DATA and STOP
 *
 * @param[in] i3cTarget         I3C target instance
 * @param[in] data              Data buffer to write
 * @param[in] num               Length of the buffer to write
 *
 * @return ARM_DRIVER_OK on successful operation, ERRNO on failure
 */
typedef int32_t (*I3cWrite)(const I3cTarget* i3cTarget, const void* data, size_t num);


struct I3cControllerStruct
{
    I3cDiscovery discovery;
    I3cSetTargetDescriptors setTargetDescriptors;
    I3cGetNbTargets getNbTargets;
    I3cGetTarget getTarget;
};

struct I3cTargetStruct
{
    I3cWrite write;
    I3cRead read;
};
