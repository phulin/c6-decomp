#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class Hero {
public:
    // XP2 declaration 0x265af40
    Hero(const GameCore::Unit::Hero &);
    // XP2 declaration 0x265afb0
    ~Hero();
    // XP2 declaration 0x265b2c0
    const GameCore::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2c1bbe0
    Hero();
    // XP2 declaration 0x2c1bd40
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2c2d5d0
    GameCore::Unit::Hero & operator=(const GameCore::Unit::Hero &);
    // XP2 declaration 0x2c40820
    GameCore::Unit::Hero & operator=(GameCore::Unit::Hero &&);
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Unit::Instance>"> m_pUnit;  // 0x0
    GameCore::HeroClassTypes m_eClass;  // 0x8
    xp2::Type<"GameCore::Player::CityID"> m_kOriginCityID;  // 0x10
};

} // namespace xp2::GameCore::Unit
