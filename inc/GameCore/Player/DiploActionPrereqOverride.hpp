#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/TechTypes.hpp"

namespace GameCore::Player {

struct DiploActionPrereqOverride {
    GameCore::AI::DiplomaticActions m_eDiploAction;
    GameCore::CivicTypes m_eCivicType;
    GameCore::TechTypes m_eTechType;
    // XP2 declaration 0x2ab8ec0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
