#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Barbarian {

class UniqueUnitClaimData {
public:
    // XP2 declaration 0x263c800
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x263d6b0
    UniqueUnitClaimData();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x0
    int m_iTribeIndex;  // 0x4
    int m_iTurnClaimed;  // 0x8
};

} // namespace xp2::GameCore::Barbarian
