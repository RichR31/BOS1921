/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bos1921.h>
#include <stdbool.h>
#include <stdint.h>

bool bos1921InputThresholdComparatorConfigure(Bos1921Handle handle, const BosComparatorConfig* config);
bool bos1921InputThresholdComparatorEnable(Bos1921Handle handle);
bool bos1921InputThresholdComparatorDisable(Bos1921Handle handle);
bool bos1921InputThresholdComparatorIsEnabled(Bos1921Handle handle, bool* isEnabled);
bool bos1921InputThresholdComparatorIsThresholdsReached(Bos1921Handle handle);

bool bos1921ForceThresholdComparatorConfigure(Bos1921Handle handle, uint8_t index, const BosComparatorConfig* config);
bool bos1921ForceThresholdComparatorEnable(Bos1921Handle handle, uint8_t index);
bool bos1921ForceThresholdComparatorDisable(Bos1921Handle handle, uint8_t index);
bool bos1921ForceThresholdComparatorIsEnabled(Bos1921Handle handle, uint8_t index, bool* isEnabled);
bool bos1921ForceThresholdComparatorIsThresholdsReached(Bos1921Handle handle, uint8_t index);
