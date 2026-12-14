#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class RequiredPowerSource {
public:
    // XP2 declaration 0x28b7570
    GameCore::City::RequiredPowerSource & operator=(const GameCore::City::RequiredPowerSource &);
    // XP2 declaration 0x28b7690
    RequiredPowerSource(const GameCore::City::RequiredPowerSource &);
    // XP2 declaration 0x28c0600
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28c15d0
    RequiredPowerSource(GameCore::City::RequiredPowerSource &&);
    // XP2 declaration 0x28c15f0
    RequiredPowerSource();
    // XP2 declaration 0x28c1760
    GameCore::City::RequiredPowerSource & operator=(GameCore::City::RequiredPowerSource &&);
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::BuildingTypes m_eBuildingSource;  // 0x4
    GameCore::ProjectTypes m_eProjectSource;  // 0x8
};

} // namespace xp2::GameCore::City
