/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bos1921.h>
#include <stdbool.h>

bool ramManagerLoadHSFeedback(const Bos1921Handle* handle, const char* feedbackString, RamPlaybackCmdPayload* ramCtrl);
