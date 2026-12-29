#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "Reconstruction/inc/Platform/Counter.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.inl"

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Time.hpp"
#include <ctime>

// The local VS2015 kit lacks the Windows SDK headers.
struct SystemTime {
    unsigned short year, month, dayOfWeek, day, hour, minute, second, milliseconds;
};

struct TimeZoneInformation {
    long bias;
    wchar_t standardName[32];
    SystemTime standardDate;
    long standardBias;
    wchar_t daylightName[32];
    SystemTime daylightDate;
    long daylightBias;
};
static_assert(sizeof(TimeZoneInformation) == 172, "TIME_ZONE_INFORMATION");

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(std::int64_t*);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(std::int64_t*);
extern "C" __declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(std::int64_t*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(TimeZoneInformation*);

namespace Platform {

timestamp_t QueryPlatformCounter() {
    std::int64_t counter;
    ::QueryPerformanceCounter(&counter);
    return counter;
}

std::int64_t GetSecondsSinceEpoch() {
    std::time_t seconds;
    std::time(&seconds);
    return seconds;
}

double CounterDeltaToSeconds(timestamp_t start, timestamp_t end) {
    static std::int64_t frequency = 0;
    if (!frequency) ::QueryPerformanceFrequency(&frequency);
    return static_cast<double>(static_cast<std::int64_t>(end - start)) / frequency;
}

int64 GetTime(bool unixMilliseconds, bool utc) {
    // FILETIME counts 100 ns intervals since 1601.
    constexpr int64 ticksPerMinute = 600000000;
    constexpr int64 unixEpoch = 116444736000000000LL;
    int64 time = 0;
    ::GetSystemTimeAsFileTime(&time);
    if (!utc) {
        TimeZoneInformation zone{};
        int64 offset = 0;
        constexpr unsigned standardTime = 1, daylightTime = 2;
        const auto mode = ::GetTimeZoneInformation(&zone);
        if (mode == standardTime) offset = (zone.bias + zone.standardBias) * ticksPerMinute;
        else if (mode == daylightTime) offset = (zone.bias + zone.daylightBias) * ticksPerMinute;
        time -= offset;
    }
    return unixMilliseconds ? (time - unixEpoch) / 10000 : time;
}

void LocalTimeFromEpoch(DateTime* result, std::int64_t seconds) {
    std::tm time;
    ::localtime_s(&time, &seconds);
    result->Year = time.tm_year + 1900;
    result->Month = time.tm_mon + 1;
    result->Day = time.tm_mday;
    result->Hour = time.tm_hour;
    result->Minute = time.tm_min;
    result->Second = time.tm_sec;
}

} // namespace Platform
#endif
