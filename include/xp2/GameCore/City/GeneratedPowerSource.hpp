#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class GeneratedPowerSource {
public:
    // XP2 declaration 0x28c0660
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::ResourceTypes m_eSource;  // 0x4
    GameCore::FixedPoint m_xSourceConsumed;  // 0x8
    xp2::Type<"GameCore::Player::CityID"> m_kToCity;  // 0x10
    GameCore::PlotCoord m_kLocation;  // 0x18
};

} // namespace xp2::GameCore::City
