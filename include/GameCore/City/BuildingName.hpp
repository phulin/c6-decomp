#pragma once

#include "Localization/String.hpp"

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class BuildingName {
public:
    // XP2 declaration 0x28634a0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    BuildingName(const GameCore::City::BuildingName &);
    ~BuildingName();
    BuildingName();
    BuildingName(GameCore::City::BuildingName &&);
    GameCore::City::BuildingName & operator=(GameCore::City::BuildingName &&);
    GameCore::City::BuildingName & operator=(const GameCore::City::BuildingName &);

    GameCore::BuildingTypes m_eBuilding;  // 0x0
    Localization::String m_sNameLocString;  // 0x8
};

} // namespace GameCore::City
