#include "Platform/Logging.hpp"

#include <cstdint>
#include <ctime>

extern "C" {
std::int64_t _time64(std::int64_t* seconds);
std::int64_t _mktime64(tm* time);
int _localtime64_s(tm* time, const std::int64_t* seconds);
}

namespace Platform {

long GetSecondsSinceEpoch(const DateTime& time);

// Linux Civ6 VA 0x3c44920
long GetSecondsSinceEpoch() {
    std::int64_t seconds;
    _time64(&seconds);
    return seconds;
}

// Linux Civ6 VA 0x3c4493b
long GetSecondsSinceEpoch(const DateTime& time) {
    tm local;
    local.tm_year = time.Year - 1900;
    local.tm_mon = time.Month - 1;
    local.tm_mday = time.Day;
    local.tm_hour = time.Hour;
    local.tm_min = time.Minute;
    local.tm_sec = time.Second;
    local.tm_isdst = -1;
    const std::int64_t seconds = _mktime64(&local);
    return seconds == -1 ? 0 : seconds;
}

// Linux Civ6 VA 0x3c4498a
void LocalTimeFromEpoch(DateTime* result, long seconds) {
    const std::int64_t value = seconds;
    tm local;
    _localtime64_s(&local, &value);
    result->Year = local.tm_year + 1900;
    result->Month = local.tm_mon + 1;
    result->Day = local.tm_mday;
    result->Hour = local.tm_hour;
    result->Minute = local.tm_min;
    result->Second = local.tm_sec;
}

} // namespace Platform
