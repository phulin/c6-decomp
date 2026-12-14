#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameEras::Reflection {

class PlayerThresholds1 {
public:
    // XP2 declaration 0x274c590
    PlayerThresholds1();
    // XP2 declaration 0x274c5c0
    GameCore::GameEras::Reflection::PlayerThresholds1 & operator=(const GameCore::GameEras::Reflection::PlayerThresholds1 &);
    // XP2 declaration 0x274c5f0
    ~PlayerThresholds1();
    // XP2 declaration 0x274c620
    bool operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
    // XP2 declaration 0x274c940
    bool operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const;
private:
    int iGoldenAgeThreshold;  // 0x0
    int iDarkAgeThreshold;  // 0x4
    int iGoldenAgeBaseThreshold;  // 0x8
    int iDarkAgeBaseThreshold;  // 0xc
    int iBaseline;  // 0x10
    xp2::Type<"eastl::vector<int, eastl::allocator>"> vThresholdShifts;  // 0x18
};

} // namespace xp2::GameCore::GameEras::Reflection
