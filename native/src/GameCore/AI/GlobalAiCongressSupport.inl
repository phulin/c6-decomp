#pragma once

#include "GameCore/AI/GlobalAi.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2037ae0
inline const GameCore::AI::CongressSupport & GlobalAi::GetCongressSupport() const {
    return m_congressSupport;
}

} // namespace GameCore::AI
