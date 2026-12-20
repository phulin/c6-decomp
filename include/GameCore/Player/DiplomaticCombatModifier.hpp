#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class DiplomaticCombatModifier {
public:
    // XP2 declaration 0x2ab8e60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    bool operator==(const DiplomaticCombatModifier&) const = default;
    GameCore::DiplomaticYieldSources m_eSource;  // 0x0
    int m_iTurnsActive;  // 0x4
    int m_iCombatBonus;  // 0x8
    bool m_bReligiousOnly;  // 0xc
};

} // namespace GameCore::Player
