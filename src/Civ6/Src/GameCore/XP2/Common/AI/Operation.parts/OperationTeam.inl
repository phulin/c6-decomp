#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x26f4ab0
inline int OperationTeam::GetStrengthAdvantage() const {
    return int(unsigned(m_localTeamStrength) - unsigned(m_localEnemyStrength));
}

} // namespace GameCore::AI::Operation
