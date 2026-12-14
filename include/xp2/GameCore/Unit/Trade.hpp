#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class Trade {
public:
    // XP2 declaration 0x2c3e040
    ~Trade();
    // XP2 declaration 0x2c48860
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Unit::Instance>"> m_pUnit;  // 0x0
    xp2::Type<"GameCore::Player::CityID"> m_kOriginTradeCity;  // 0x8
    xp2::Type<"GameCore::Player::CityID"> m_kDestinationTradeCity;  // 0x10
    xp2::Type<"Types::StaticArray<int, 5>"> m_vDomainPlunderImmunities;  // 0x18
};

} // namespace xp2::GameCore::Unit
