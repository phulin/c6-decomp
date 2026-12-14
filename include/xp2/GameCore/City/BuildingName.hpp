#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class BuildingName {
public:
    // XP2 declaration 0x28634a0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2869ed0
    BuildingName(const GameCore::City::BuildingName &);
    // XP2 declaration 0x2869ef0
    ~BuildingName();
    // XP2 declaration 0x286a000
    BuildingName();
    // XP2 declaration 0x286b5d0
    BuildingName(GameCore::City::BuildingName &&);
    // XP2 declaration 0x286b740
    GameCore::City::BuildingName & operator=(GameCore::City::BuildingName &&);
    // XP2 declaration 0x286bc60
    GameCore::City::BuildingName & operator=(const GameCore::City::BuildingName &);
private:
    GameCore::BuildingTypes m_eBuilding;  // 0x0
    xp2::Type<"Localization::String"> m_sNameLocString;  // 0x8
};

} // namespace xp2::GameCore::City
