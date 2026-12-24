#pragma once

#include <cstdint>
#include <ctime>

namespace ASL {

// Aspyr's porting layer for Windows calls. Civ6 passes these times in memory,
// so the class cannot be trivially copyable.
template<long Offset, long Numerator, long Denominator>
struct ASL_EpochTime {
    std::int64_t count;

    explicit ASL_EpochTime(std::int64_t value) : count(value) {}
    ASL_EpochTime(const ASL_EpochTime& other) : count(other.count) {}
};
using UnixTime = ASL_EpochTime<0, 1, 1>;

tm ASL_ToLocalStdTm(const UnixTime& time);
UnixTime ASL_LocalStdTmToTime(const tm& time);

} // namespace ASL
