#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DiplomaticYieldSources.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct DiplomaticYieldModifier {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    GameCore::YieldTypes m_eYieldType;
    int m_iYieldModifier;
    bool m_bStackWithOtherDiploYieldModifiers;
    // XP2 declaration 0x2ab8da0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
