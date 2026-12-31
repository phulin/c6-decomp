#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"

namespace Platform {

void GetLoggingOptions(std::uint64_t& enabled, std::uint64_t& options);
std::int64_t GetSecondsSinceEpoch();
void LocalTimeFromEpoch(DateTime* result, std::int64_t seconds);
void LogEvent(const wchar_t* channel, const char* message, unsigned int length);

} // namespace Platform

// The 2024 Windows release skips the entry when the length cannot be computed.
#ifdef _MSC_VER
#define LOG_IF_FORMATTED(length) if ((length) != static_cast<uint>(-1))
#else
#define LOG_IF_FORMATTED(length)
#endif

// Writes a formatted line to a log channel, prefixed with the local time when timestamps are enabled.
// The arguments are evaluated once more for sizing when they are.
#define LOG_EVENT(channel, file, line, ...) do { \
    char szTmp[0x117]; \
    const uint uiMaxBufferSize = sizeof(szTmp); \
    uint uiLen; \
    uint64 globalTimestampEnable = 1; \
    uint64 globalDisplayAssertEnable = 1; \
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable); \
    if (globalTimestampEnable) { \
        Platform::DateTime time; \
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch()); \
        char szTmp2[0x100]; \
        uiLen = Platform::vscprintf_dargs(__VA_ARGS__); \
        LOG_IF_FORMATTED(uiLen) { \
        const uint uiTimestampLength = Platform::snprintf( \
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", \
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second); \
        uint uiTotalLength = uiTimestampLength + uiLen; \
        const uint uiFullLength = uiTotalLength + 1; \
        if (uiTotalLength > uiMaxBufferSize) { \
            char* szHeapTmp = static_cast<char*>(Platform::Malloc(uiFullLength, file, line, 3, 0)); \
            char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(uiFullLength, file, line, 3, 0)); \
            Platform::memset(szHeapTmp, 0, uiFullLength); \
            Platform::memset(szHeapTmp2, 0, uiFullLength); \
            Platform::snprintf(szHeapTmp, uiTotalLength, __VA_ARGS__); \
            Platform::strncat(szHeapTmp2, szTmp, uiTotalLength); \
            Platform::strncat(szHeapTmp2, szHeapTmp, uiTotalLength); \
            Platform::LogEvent(channel, szHeapTmp2, uiTotalLength); \
            Platform::Free(szHeapTmp); \
            Platform::Free(szHeapTmp2); \
        } else { \
            Platform::snprintf(szTmp2, sizeof(szTmp2), __VA_ARGS__); \
            Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength); \
            Platform::LogEvent(channel, szTmp, \
                               uiTotalLength < uiMaxBufferSize ? uiTotalLength : uiMaxBufferSize); \
        } \
        } \
    } else { \
        uiLen = Platform::snprintf(szTmp, uiMaxBufferSize, __VA_ARGS__); \
        Platform::LogEvent(channel, szTmp, uiLen); \
    } \
} while (false)
