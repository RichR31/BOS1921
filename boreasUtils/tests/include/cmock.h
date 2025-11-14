/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include "gmock/gmock.h"
#include <iostream>

#define STR(x) #x
#define XSTR(x) STR(x)

//Store the MOCK instance in a static pointer for C function call
#define STATIC_MOCK_INSTANCE(NAMESPACE, CLASS_NAME, NAME, INIT_FUNCTION)  static NAMESPACE::CLASS_NAME *NAME = nullptr;   \
                                                                                                                          \
                                                           NAMESPACE::CLASS_NAME::CLASS_NAME()                            \
                                                           {                                                              \
                                                               if (NAME == nullptr) { NAME = this; }                      \
                                                               INIT_FUNCTION;                                             \
                                                           }                                                              \
                                                                                                                          \
                                                           NAMESPACE::CLASS_NAME::~CLASS_NAME()                           \
                                                           {                                                              \
                                                               if (NAME == this) { NAME = nullptr;}                       \
                                                           }


#define MOCK_C_FUNCTION(_GoogleMock, _return, _cFunction, _args, ...)                                    \
extern "C"{                                                                                              \
_return _cFunction _args                                                                                 \
{                                                                                                        \
    if(_GoogleMock==nullptr)                                                                             \
    {                                                                                                    \
        throw std::runtime_error("Mock is null: "  XSTR(_GoogleMock) "->"  XSTR(_cFunction));            \
    }                                                                                                    \
    return _GoogleMock -> _cFunction ( __VA_ARGS__ );                                                    \
}                                                                                                        \
}

#define MOCK_C_FUNCTION_NAME(_GoogleMock, _return, _gMockMethod, _cFunction, _args, ...) \
extern "C"{ \
_return _cFunction _args \
{ \
 return _GoogleMock . _gMockMethod ( __VA_ARGS__ ); \
} \
}

#define MOCK

MATCHER_P2(HasBytes, bytes, size, "Array Comp")
{
    bool res = false;


    std::vector<uint8_t> expected(reinterpret_cast<const uint8_t*>(bytes),
                                  reinterpret_cast<const uint8_t*>(bytes) + size);
    std::vector<uint8_t> received(reinterpret_cast<const uint8_t*>(arg),
                                  (reinterpret_cast<const uint8_t*>(arg)) + size);

    res = expected == received;

    return res;
}

MATCHER_P3(HasBytesAt, bytes, offset, size, "Array Comparison with offset")
{
    bool res = false;

    if (arg != NULL)
    {
        res = memcmp(bytes, (reinterpret_cast<const uint8_t*>(arg)) + offset, size) == 0;
    }

    return res;
}

MATCHER_P(CopyParam, param, "Intercept Parameter Value")
{
    *param = arg;
    return true;
}

MATCHER_P2(CopyArray, bytes, size, "Copy byte array")
{
    bool res = false;

    if (arg != NULL)
    {
        memcpy(arg, bytes, size);
        res = true;
    }

    return res;
}
