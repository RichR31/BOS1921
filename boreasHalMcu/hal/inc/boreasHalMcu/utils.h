/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once
#ifndef DATA_ARRAY_LENGTH
#define DATA_ARRAY_LENGTH(array) (sizeof(array) / sizeof((array)[0]))
#endif

#ifndef container_of
#if defined(__GNUC__)
#define container_of(ptr, type, member)                                                                                \
    ({                                                                                                                 \
        const typeof(((type*)0)->member)* __mptr = (ptr);                                                              \
        (type*)((char*)__mptr - offsetof(type, member));                                                               \
    })
#else
// No type check checks but works without GCC block expressions ({})
#define container_of(ptr, type, member) ((type*)((char*)(ptr) - offsetof(type, member)))
#endif
#endif
