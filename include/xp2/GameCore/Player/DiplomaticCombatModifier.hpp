#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DiplomaticCombatModifier {
public:
    // XP2 declaration 0x2ab8e60
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::DiplomaticYieldSources m_eSource;  // 0x0
    int m_iTurnsActive;  // 0x4
    int m_iCombatBonus;  // 0x8
    bool m_bReligiousOnly;  // 0xc
};

} // namespace xp2::GameCore::Player
