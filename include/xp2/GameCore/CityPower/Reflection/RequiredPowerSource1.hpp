#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityPower::Reflection {

class RequiredPowerSource1 {
public:
    // XP2 declaration 0x271d510
    RequiredPowerSource1();
    // XP2 declaration 0x271e1a0
    GameCore::CityPower::Reflection::RequiredPowerSource1 & operator=(const GameCore::CityPower::Reflection::RequiredPowerSource1 &);
    // XP2 declaration 0x271e2c0
    RequiredPowerSource1(const GameCore::CityPower::Reflection::RequiredPowerSource1 &);
    // XP2 declaration 0x271f360
    RequiredPowerSource1(GameCore::CityPower::Reflection::RequiredPowerSource1 &&);
    // XP2 declaration 0x271f480
    GameCore::CityPower::Reflection::RequiredPowerSource1 & operator=(GameCore::CityPower::Reflection::RequiredPowerSource1 &&);
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::BuildingTypes m_eBuildingSource;  // 0x4
    GameCore::ProjectTypes m_eProjectSource;  // 0x8
};

} // namespace xp2::GameCore::CityPower::Reflection
