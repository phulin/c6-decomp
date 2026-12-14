#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class TemporaryPowerSource {
public:
    // XP2 declaration 0x28b7250
    GameCore::City::TemporaryPowerSource & operator=(const GameCore::City::TemporaryPowerSource &);
    // XP2 declaration 0x28b7380
    TemporaryPowerSource(const GameCore::City::TemporaryPowerSource &);
    // XP2 declaration 0x28c0570
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28c10a0
    TemporaryPowerSource(GameCore::City::TemporaryPowerSource &&);
    // XP2 declaration 0x28c1240
    GameCore::City::TemporaryPowerSource & operator=(GameCore::City::TemporaryPowerSource &&);
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::ResourceTypes m_eSource;  // 0x4
    xp2::Type<"GameCore::Player::CityID"> m_kFromCity;  // 0x8
};

} // namespace xp2::GameCore::City
