#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Barbarian {

class UniqueUnitClaimData {
public:
    // XP2 declaration 0x263c800
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x263d6b0
    UniqueUnitClaimData();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x0
    int m_iTribeIndex;  // 0x4
    int m_iTurnClaimed;  // 0x8
};

} // namespace GameCore::Barbarian
