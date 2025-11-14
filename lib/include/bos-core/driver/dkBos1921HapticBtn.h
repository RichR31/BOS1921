/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bos1921.h>
#include <bos-core/hapticButton/hapticButton.h>

typedef enum
{
    BOS1921_BUTTON_IMPL_HYBRID_VOLTAGE_FORCE_SENSING,
    BOS1921_BUTTON_IMPL_FORCE_INTEGRAL,
} Bos1921ButtonImpl;

const HapticButton* dkBos1921HapticBtnInitialize(Bos1921Handle handle);

const HapticButton* dkBos1921HapticBtnInitializeByMode(Bos1921Handle handle, Bos1921ButtonImpl impl);
