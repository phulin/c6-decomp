#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x206d950
inline const GameCore::AI::ActionList & DiplomaticState::GetAllowedActions() const {
    return m_allowedActions;
}

} // namespace GameCore::AI
