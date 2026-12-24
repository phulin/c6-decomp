#include "ASL/Time.hpp"

namespace ASL {

// Linux Civ6 VA 0x2d7dde4
tm ASL_ToLocalStdTm(const UnixTime& time) {
    const time_t seconds = time.count;
    tm local = {};
    localtime_r(&seconds, &local);
    return local;
}

// Linux Civ6 VA 0x2d7de78
UnixTime ASL_LocalStdTmToTime(const tm& time) {
    tm local = time;
    const time_t seconds = mktime(&local);
    // The most negative count marks a time that does not exist.
    return UnixTime(seconds != -1 ? seconds : INT64_MIN);
}

} // namespace ASL
