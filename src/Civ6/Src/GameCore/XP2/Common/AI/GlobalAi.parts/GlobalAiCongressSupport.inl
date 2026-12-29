#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2037ae0
inline const GameCore::AI::CongressSupport & GlobalAi::GetCongressSupport() const {
    return m_congressSupport;
}

} // namespace GameCore::AI
