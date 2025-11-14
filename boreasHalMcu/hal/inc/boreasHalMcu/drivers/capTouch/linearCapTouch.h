/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct _LinearCapTouch LinearCapTouch;

typedef enum
{
    TOUCH,
    RELEASED,
} LinearCapTouchState;

typedef struct
{
    LinearCapTouchState state;
    int16_t position;
    uint16_t minPosition;
    uint16_t maxPosition;
} LinearCapTouchInfo;

typedef struct
{
    const LinearCapTouch* linearCapTouch;
    const LinearCapTouchInfo* info;
} LinearCapTouchEvent;


typedef void (*LinearCapTouchListener)(const LinearCapTouch* capTouch, const LinearCapTouchInfo* info);


typedef bool (*LinearCapTouchGetInfo)(const LinearCapTouch* capTouch, LinearCapTouchInfo* info);
typedef bool (*LinearCapTouchSetListener)(const LinearCapTouch* capTouch, LinearCapTouchListener listener);


struct _LinearCapTouch
{
    LinearCapTouchGetInfo getInfo;
    LinearCapTouchSetListener setListener;
};
