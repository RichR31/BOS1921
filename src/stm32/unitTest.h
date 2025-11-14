/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef UNIT_TEST
// #include <assert.h>

// #define assert_param(x) assert(x)

#define UNIT_TEST_FUNCTION(funct) funct
#define NOT_UNIT_TEST_IDENTIFIER(identifier)
#else
#define UNIT_TEST_FUNCTION(funct)
#define NOT_UNIT_TEST_IDENTIFIER(identifier) identifier
#endif
