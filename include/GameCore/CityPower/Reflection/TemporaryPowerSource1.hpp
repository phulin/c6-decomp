#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityPower::Reflection {

class TemporaryPowerSource1 {
public:
    // XP2 declaration 0x271d470
    TemporaryPowerSource1();
    // XP2 declaration 0x271de90
    GameCore::CityPower::Reflection::TemporaryPowerSource1 & operator=(const GameCore::CityPower::Reflection::TemporaryPowerSource1 &);
    // XP2 declaration 0x271dfc0
    TemporaryPowerSource1(const GameCore::CityPower::Reflection::TemporaryPowerSource1 &);
    // XP2 declaration 0x271f030
    TemporaryPowerSource1(GameCore::CityPower::Reflection::TemporaryPowerSource1 &&);
    // XP2 declaration 0x271f160
    GameCore::CityPower::Reflection::TemporaryPowerSource1 & operator=(GameCore::CityPower::Reflection::TemporaryPowerSource1 &&);
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::ResourceTypes m_eSource;  // 0x4
    GameCore::Player::CityID m_kFromCity;  // 0x8
};

} // namespace GameCore::CityPower::Reflection
