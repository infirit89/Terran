#pragma once

#include "Log.h"
#include "PlatformCheck.h"

#if defined(TR_WINDOWS)
#    define TR_DEBUGBREAK __debugbreak
#elif defined(TR_MACOSX)
#    define TR_DEBUGBREAK __builtin_trap
#elif defined(TR_LINUX)
#    define TR_DEBUGBREAK __builtin_trap
#endif

#if defined(TR_DEBUG)
#    define TR_ASSERT(condition, ...)           \
        if (!(condition)) {                     \
            TR_ERROR(TR_LOG_CORE, __VA_ARGS__); \
            TR_DEBUGBREAK();                    \
        }
#elif defined(TR_RELEASE)
#    define TR_ASSERT(condition, ...) do { } while(false)
#endif
