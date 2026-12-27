#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/CivilizationTypes.hpp"

namespace GameCore::Player {

struct BannedDiploActionsSpecificCivilizations {
    GameCore::AI::DiplomaticActions m_eDiploAction;
    GameCore::CivilizationTypes m_eCivilization;
    // XP2 declaration 0x2ab8f20
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
