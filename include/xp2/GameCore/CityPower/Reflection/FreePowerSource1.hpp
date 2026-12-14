#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityPower::Reflection {

class FreePowerSource1 {
public:
    // XP2 declaration 0x271d1a0
    FreePowerSource1(const GameCore::CityPower::Reflection::FreePowerSource1 &);
    // XP2 declaration 0x271d3d0
    FreePowerSource1();
    // XP2 declaration 0x271dbe0
    GameCore::CityPower::Reflection::FreePowerSource1 & operator=(const GameCore::CityPower::Reflection::FreePowerSource1 &);
    // XP2 declaration 0x271e6f0
    FreePowerSource1(GameCore::CityPower::Reflection::FreePowerSource1 &&);
    // XP2 declaration 0x271e890
    GameCore::CityPower::Reflection::FreePowerSource1 & operator=(GameCore::CityPower::Reflection::FreePowerSource1 &&);
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::FreePowerSourceTypes m_eSource;  // 0x4
    int m_iNumUniqueSources;  // 0x8
    GameCore::PlotCoord m_kLocation;  // 0xc
};

} // namespace xp2::GameCore::CityPower::Reflection
