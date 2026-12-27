#pragma once

#include "Libraries.hpp"

namespace GameCore::GameEras::Reflection {

struct PlayerThresholds1 {
    int iGoldenAgeThreshold;
    int iDarkAgeThreshold;
    int iGoldenAgeBaseThreshold;
    int iDarkAgeBaseThreshold;
    int iBaseline;
    eastl::vector<int, eastl::allocator> vThresholdShifts;
    // XP2 declaration 0x274c940
    bool operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
    // XP2 declaration 0x274c620
    bool operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
};

} // namespace GameCore::GameEras::Reflection
