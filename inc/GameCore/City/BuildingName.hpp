#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/BuildingTypes.hpp"
#include "Localization/String.hpp"

namespace GameCore::City {

struct BuildingName {
    GameCore::BuildingTypes m_eBuilding;
    Localization::String m_sNameLocString;
    // XP2 declaration 0x28634a0
    AutoVariableString toString() const;
};

} // namespace GameCore::City
