/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include <string.h>
#include <stdint.h>

typedef enum
{
    LogLevel_Error = 0,
    LogLevel_Warning = 1,
    LogLevel_Info = 2,
    LogLevel_Debug = 3,

    LogLevel_Length
} LogLevel;

void logSetLevel(LogLevel level);

void logMessage(LogLevel level, const char* fmt, ...);

void dumpStackTraceImpl(void);

#ifdef __KERNEL__
#define __FILENAME__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)
#else
#define __FILENAME__ (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)
#endif

#ifdef NO_FILE_NAME
#undef __FILENAME__
#define __FILENAME__ ""
#endif

#ifdef LOGGER_ENABLED

#define logErrorParams() \
            logError("Wrong param: %s:%s:%d", __FILENAME__, __func__, __LINE__)

#define logInfo(fmt, ...) \
logMessage(LogLevel_Info,  "%s:%d "fmt, __FILENAME__, __LINE__, ##__VA_ARGS__)

#define logError(fmt, ...) \
logMessage(LogLevel_Error, "%s:%d "fmt, __FILENAME__, __LINE__, ##__VA_ARGS__)

#define logDebug(fmt, ...) \
logMessage(LogLevel_Debug,  "%s:%d "fmt, __FILENAME__, __LINE__, ##__VA_ARGS__)

#define logWarn(fmt, ...) \
logMessage(LogLevel_Warning,  "%s:%d "fmt, __FILENAME__, __LINE__, ##__VA_ARGS__)
#else

#define logErrorParams()    do{}while(0)

#define logInfo(fmt, ...)   do{}while(0)

#define logError(fmt, ...)  do{}while(0)

#define logDebug(fmt, ...)  do{}while(0)

#define logWarn(fmt, ...)   do{}while(0)

#endif


#ifdef __KERNEL__
#define dumpStackTrace() dumpStackTraceImpl()
#else
#define dumpStackTrace()
#endif
