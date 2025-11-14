/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/bosDef.h>
#include <bos-core/stream/bosStream.h>
#include <stdint.h>

#include "bosDriver.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef BOS_FIFO_SERVICE_DEFAULT_FIFO_USED_SIZE
#define BOS_FIFO_SERVICE_DEFAULT_FIFO_USED_SIZE (64)
#endif

#ifndef BOS_FIFO_SERVICE_DEFAULT_TIMEOUT_US
#define BOS_FIFO_SERVICE_DEFAULT_TIMEOUT_US (10000)
#endif

#ifndef BOS_FIFO_SERVICE_NB_OUTPUT
#define BOS_FIFO_SERVICE_NB_OUTPUT (0)
#endif

#ifndef BOS_FIFO_SERVICE_NB_CONTEXT
#define BOS_FIFO_SERVICE_NB_CONTEXT (0)
#endif

typedef const void* BosFifoService;

typedef enum
{
    BOS_FIFO_SERVICE_EVENT_TIMEOUT = 0,
    BOS_FIFO_SERVICE_EVENT_STREAM_ERROR,
    BOS_FIFO_SERVICE_EVENT_PLAYBACK_DONE,
} BosFifoServiceEvent;

typedef bool (*FifoIsEmpty)(BosHandle handle, bool* isEmpty);
typedef bool (*FifoGetSpaceAvailable)(BosHandle handle, uint16_t* spaceAvailable);
typedef bool (*FifoGetSize)(BosHandle handle, uint16_t* size);
typedef bool (*FifoWrite)(BosHandle handle, const int16_t* data, uint16_t dataLen);


typedef struct
{
    FifoIsEmpty isEmpty;
    FifoGetSpaceAvailable getSpaceAvailable;
    FifoGetSize getSize;
    FifoWrite write;
} FifoApi;

/**
 * @brief Callback function called when a event occurred.
 *
 * @param[in] instance  The instance of the service.
 * @param[in] userData  The user data passed to the service.
 * @param[in] event     The event that occurred.
 */
typedef void (*BosFifoServiceCallback)(BosFifoService instance, const void* userData, BosFifoServiceEvent event);

/**
 * @brief Create a new instance of FIFO service.
 *
 * A FIFO service instance is used to manage transfer from a BosStream to one or more Bos IC's FIFO.
 *
 * @param outputDescriptor  The output descriptor that contains the information about the output.
 * @param fifoApi           The API to use to access the FIFO.
 * @param handleArray       An array of BosHandle that contains the handles of the FIFO to use.
 * @param nbHandle          The number of handles in the handleArray. This value must be greater than 0.
 *
 * @return An instance of BosFifoService or NULL if an error occurred.
 */
BosFifoService bosFifoServiceCreate(const BosOutputDescriptor* outputDescriptor, const FifoApi* fifoApi,
                                    BosHandle* handleArray, uint8_t nbHandle);


/**
 * Free a BosFifoService instance.
 *
 * @note The BosStream instance attached to the service is not freed. Its the responsibility of the service user
 * to free it.
 *
 * @param instance      BosFifoService instance to free.
 */
void bosFifoServiceFree(BosFifoService instance);

/**
 * @brief Get the maximum number of samples that can be stored in the BOS IC FIFO at any moment.
 * *
 * @param instance      BosFifoService instance.
 *
 * @return The maximum number of samples used in the FIFO.
 */
uint16_t bosFifoServiceGetFifoUsedSize(BosFifoService instance);

/**
 * @brief Set the maximum number of samples that can be stored in the BOS IC FIFO at any moment.
 *
 * @note Reducing this value will reduce the size of the initial chunk of data sent to the BOS IC FIFO and the
 * transmission delay.
 *
 * @param instance      BosFifoService instance.
 * @param fifoUsedSize  The maximum number of samples used in the FIFO.
 *
 * @return true if the value was set, false otherwise.
 */
bool bosFifoServiceSetFifoUsedSize(BosFifoService instance, uint16_t fifoUsedSize);

/**
 * @brief Attach a BosStream to this instance of BosFifoService.
 *
 * @param instance      BosFifoService instance.
 * @param stream        BosStream instance.
 *
 * @return true if the stream was attached, false otherwise.
 */
bool bosFifoServiceSetStream(BosFifoService instance, const BosStream* stream);

/**
 * @brief Set the inactivity timeout in microseconds. The inactivity timeout is
 *
 * This period defines the time during which the size available in FIFO must increase. If the available size does
 * not increase once this period has elapsed, an error is generated and the transfer is stopped. If the timeout
 * occurred and a callback is configured, the callback is called with the event BOS_FIFO_SERVICE_EVENT_TIMEOUT.
 *
 * @param instance      BosFifoService instance.
 * @param timeoutUs     The timeout in microseconds.
 *
 * @return true if the timeout was set, false otherwise.
 */
bool bosFifoServiceSetInactivityTimeout(BosFifoService instance, uint32_t timeoutUs);

/**
 * @brief Set the callback that will be called when an event occurs.
 *
 * @param instance      BosFifoService instance.
 * @param callback      The callback function.
 * @param userData      The user data that will be passed to the callback.
 *
 * @return true if the callback was set, false otherwise.
 */
bool bosFifoServiceSetCallback(BosFifoService instance, BosFifoServiceCallback callback, const void* userData);

/**
 * @brief Start the transfer of data from the BosStream to the BOS ICs FIFO.
 *
 * @note First transfer is done immediately. The next transfers are done by function bosFifoServiceRoutine.
 * @note In continuous mode, the transfer is done until bosFifoServiceStop is called or an error occurred. If BosStream
 * is read until the end, the BosStream is rewinded and the transfer is restarted.
 *
 * @param instance      BosFifoService instance.
 * @param isContinuous  one shot only or continuous transfer.
 *
 * @return true if the transfer was started, false otherwise.
 */
bool bosFifoServiceStart(BosFifoService instance, bool isContinuous);

/**
 * @brief Stop the transfer of data from the BosStream to the BOS ICs FIFO.
 *
 * @note In one shot mode, this function has no effect. The transfer is stopped when the BosStream reaches end.
 * @note In continuous mode, the continuous state of the transfer is disable. The transfer is stopped when the
 * BosStream reaches the end. If the BosStream as "no end", the user of the service is responsible to put the BosStream
 * in the appropriate state to stop the transfer.
 * @note The BosStream is read until the end to ensure the final value sent to the BOS ICs FIFO is a valid value.
 *
 * @param instance      BosFifoService instance.
 *
 * @return
 */
bool bosFifoServiceStop(BosFifoService instance);

/**
 * @brief Returns the state of the transfer.
 *
 * @param instance      BosFifoService instance.
 *
 * @return true if the transfer is in progress, false otherwise.
 */
bool bosFifoServiceInProgress(BosFifoService instance);

#ifdef __cplusplus
}
#endif
