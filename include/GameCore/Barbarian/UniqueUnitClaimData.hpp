#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Barbarian {

class UniqueUnitClaimData {
public:
    // XP2 declaration 0x263c800
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    UniqueUnitClaimData();
    UniqueUnitClaimData(UnitTypes unit, int tribe = -1, int turn = -1)
        : m_eUnitType(unit), m_iTribeIndex(tribe), m_iTurnClaimed(turn) {}

    GameCore::UnitTypes m_eUnitType;  // 0x0
    int m_iTribeIndex;  // 0x4
    int m_iTurnClaimed;  // 0x8
};

} // namespace GameCore::Barbarian
