#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DiplomaticYieldSources.hpp"

namespace GameCore::Player {

struct DiplomaticMovementModifier {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iExtraMoves;
    // XP2 declaration 0x2ab8e00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
