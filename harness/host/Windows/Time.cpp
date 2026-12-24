#include "ASL/Time.hpp"

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <ctime>

extern "C" {

// Linux Civ6 VA 0x2d77698
int _vscprintf(const char* format, va_list arguments) {
    char unused;
    return vsnprintf(&unused, 1, format, arguments);
}

// Linux Civ6 VA 0x2d782b1
int _localtime64_s(tm* time, const std::int64_t* seconds) {
    *time = ASL::ASL_ToLocalStdTm(ASL::UnixTime{*seconds});
    return 0;
}

// Linux Civ6 VA 0x2d782fe
std::int64_t _time64(std::int64_t* seconds) {
    const std::int64_t now = time(nullptr);
    if (seconds) *seconds = now;
    return now;
}

// Linux Civ6 VA 0x2d78313
std::int64_t _mktime64(tm* time) { return ASL::ASL_LocalStdTmToTime(*time).count; }
}
