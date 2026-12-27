#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DiplomaticYieldSources.hpp"

namespace GameCore::Player {

struct DiplomaticCombatModifier {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iCombatBonus;
    bool m_bReligiousOnly;
    // XP2 declaration 0x2ab8e60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
