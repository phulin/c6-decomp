#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe2580
inline const GameCore::AI::CultureAi & Instance::GetCultureAI() const {
    return *m_pkCultureAi;
}

} // namespace GameCore::Player
