/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <bos-core/bosDef.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifndef EVENT_BUS_LISTENER_LENGTH
#define EVENT_BUS_LISTENER_LENGTH (0)
#endif

#ifndef EVENT_TYPE_APP_LIST
#define EVENT_TYPE_APP_LIST
#endif

#include "boreasUtils/unitTest.h"

#define EVENT_TYPE_CORE_LIST                                                                                           \
    X(BOS_IC_FORCE, "Boreas IC Force")                                                                                 \
    X(BOS_IC_REALTIME_SENSING, "Boreas IC Realtime Sensing")                                                           \
    X(BOS_IC_INPUT, "Boreas IC Input")                                                                                 \
    X(BOS_IC_OUTPUT, "Boreas IC Output")                                                                               \
    X(BOS_IC_STATUS, "Boreas IC Status")                                                                               \
    X(BOS_IC_INTERRUPT, "Boreas IC Interrupt")                                                                         \
    X(BOS_IC_BUTTON, "Boreas IC Button")                                                                               \
    X(BOS_IC_COMPARATOR, "Boreas IC Comparator")                                                                       \
    X(HAPTIC_BUTTON, "Haptic Button")                                                                                  \
    X(DATA_HANDLER, "Data link")                                                                                       \
    X(BOS_IC_MONITORING, "Boreas IC Monitoring")                                                                       \
    X(SLIDER_EVENT, "Slider Event")                                                                                    \
    X(CAPTOUCH_KEY, "Captouch key")                                                                                    \
    X(CAPTOUCH_SLIDER, "Captouch slider")                                                                              \
    X(LINEAR_CAPTOUCH, "Linear Captouch")


typedef enum
{
#define X(EVENT_TYPE, DESCRIPTION) EVENT_TYPE_##EVENT_TYPE,

    EVENT_TYPE_CORE_LIST EVENT_TYPE_APP_LIST
#undef X
        EVENT_TYPE_ENUM_LENGTH
} EventType;

typedef void (*EventListener)(EventType type, uint32_t eventId, const void* data, size_t length, void* arg);

/**
 * @brief Initiate event bus
 *
 * @return  True if the operation succeed, otherwise false
 */
bool eventBusInit(void);

/**
 * @brief Subscribe a listener callback to a specific event type with an arg
 *
 * @param listener Callback listener
 * @param type     Event type to subscribe to.
 * @param arg      Provide arg to use when calling the listener
 *
 * @return  True if the operation succeed, otherwise false
 */
bool eventBusSubscribeArg(EventListener listener, EventType type, void* arg);

/**
 * @brief Subscribe a listener callback to a specific event type
 *
 * @param listener Callback listener
 * @param type     Event type to subscribe to.
 *
 * @return  True if the operation succeed, otherwise false
 */
#define eventBusSubscribe(listener, type) eventBusSubscribeArg(listener, type, NULL)

/**
 * @brief Unsubscribe a listener to a specific event type
 *
 * @param listener  Callback listener
 * @param type      Event type to unsubscribe to.
 * @param arg       Argument to match with the listener to unsubscribe.
 *
 * @note: If the pair (listener + arg) doesn't match no listener will be removed
 *
 * @return  True if the operation succeed, otherwise false
 */
bool eventBusUnsubscribeArg(EventListener listener, EventType type, void* arg);

/**
 * @brief Unsubscribe a listener to a specific event type
 *
 * @param listener  Callback listener
 * @param type      Event type to unsubscribe to.
 *
 * @return  True if the operation succeed, otherwise false
 */
#define eventBusUnsubscribe(listener, type) eventBusUnsubscribeArg(listener, type, NULL)

/**
 * @brief Publish event to listeners
 *
 * @param type      Event type
 * @param eventDesc An optional (can be NULL) string to describe the event
 * @param data      Event data to decode according to the publisher data structure definition
 * @param length    Event data length
 *
 * @return void
 */
void eventBusPublish(EventType type, uint32_t eventId, const char* eventDesc, const void* data, size_t length);

UNIT_TEST_FUNCTION(void eventBusDestroy(););

#ifdef __cplusplus
}
#endif
