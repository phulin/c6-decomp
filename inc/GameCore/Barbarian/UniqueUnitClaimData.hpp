#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/UnitTypes.hpp"

namespace GameCore::Barbarian {

class UniqueUnitClaimData {
public:
    GameCore::UnitTypes m_eUnitType;
    int m_iTribeIndex;
    int m_iTurnClaimed;
    // XP2 declaration 0x263d6b0
    UniqueUnitClaimData();
    // XP2 declaration 0x263c800
    AutoVariableString toString() const;
};

} // namespace GameCore::Barbarian
