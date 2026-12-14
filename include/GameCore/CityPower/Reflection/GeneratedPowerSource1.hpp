#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityPower::Reflection {

class GeneratedPowerSource1 {
public:
    // XP2 declaration 0x271d290
    GeneratedPowerSource1(const GameCore::CityPower::Reflection::GeneratedPowerSource1 &);
    // XP2 declaration 0x271d5a0
    GeneratedPowerSource1();
    // XP2 declaration 0x271e470
    GameCore::CityPower::Reflection::GeneratedPowerSource1 & operator=(const GameCore::CityPower::Reflection::GeneratedPowerSource1 &);
    // XP2 declaration 0x271eaf0
    GeneratedPowerSource1(GameCore::CityPower::Reflection::GeneratedPowerSource1 &&);
    // XP2 declaration 0x271ec90
    GameCore::CityPower::Reflection::GeneratedPowerSource1 & operator=(GameCore::CityPower::Reflection::GeneratedPowerSource1 &&);
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::ResourceTypes m_eSource;  // 0x4
    GameCore::FixedPoint m_xSourceConsumed;  // 0x8
    GameCore::Player::CityID m_kToCity;  // 0x10
    GameCore::PlotCoord m_kLocation;  // 0x18
};

} // namespace GameCore::CityPower::Reflection
