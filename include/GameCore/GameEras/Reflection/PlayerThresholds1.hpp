#pragma once

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameEras::Reflection {

// Linux XP2 RVA 0x274c590 (implicit default constructor)
// Linux XP2 RVA 0x274c5c0 (implicit copy assignment)
// Linux XP2 RVA 0x274c5f0 (implicit destructor)
class PlayerThresholds1 {
public:
    bool operator!=(const PlayerThresholds1& rhs) const;
    bool operator==(const PlayerThresholds1& rhs) const;
    int iGoldenAgeThreshold;  // 0x0
    int iDarkAgeThreshold;  // 0x4
    int iGoldenAgeBaseThreshold;  // 0x8
    int iDarkAgeBaseThreshold;  // 0xc
    int iBaseline;  // 0x10
    eastl::vector<int> vThresholdShifts;  // 0x18
};

} // namespace GameCore::GameEras::Reflection
