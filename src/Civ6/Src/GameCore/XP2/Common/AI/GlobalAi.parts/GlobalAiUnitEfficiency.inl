#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x21c1230
inline const GameCore::AI::UnitEfficiencyManager & GlobalAi::GetUnitEfficiencyManager() const {
    return m_unitEfficiencies;
}

} // namespace GameCore::AI
