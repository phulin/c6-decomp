#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DiplomaticSourceTypes.hpp"
#include "GameCore/DiplomaticVisibilitySources.hpp"

namespace GameCore::Player {

struct DiploVisibilityAddition {
    int m_iAmount;
    GameCore::DiplomaticVisibilitySources m_eSource;
    GameCore::DiplomaticSourceTypes m_eSourceType;
    // XP2 declaration 0x2ab8c60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
