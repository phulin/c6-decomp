#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityPower::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2718270
    Variants1();
    // XP2 declaration 0x271d600
    GameCore::CityPower::Reflection::Variants1 & operator=(const GameCore::CityPower::Reflection::Variants1 &);
private:
    GameCore::FixedPoint m_xFreePower;  // 0x0
    GameCore::FixedPoint m_xTemporaryPower;  // 0x4
    GameCore::FixedPoint m_xRequiredPower;  // 0x8
    bool m_bFullyPowered;  // 0xc
    bool m_bFullyPoweredByActiveProject;  // 0xd
};

} // namespace xp2::GameCore::CityPower::Reflection
