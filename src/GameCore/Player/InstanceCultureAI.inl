#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe2580
inline const GameCore::AI::CultureAi & Instance::GetCultureAI() const {
    return *m_pkCultureAi;
}

} // namespace GameCore::Player
