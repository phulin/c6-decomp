#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
namespace GameCore::AI {
inline GameCore::FixedPoint UnitEfficiencyManager::GetEfficiency(
    GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const {
    return m_efficiencies[unsigned(aggressor) * m_numUnitTypes + unsigned(defender)];
}
}
namespace GameCore::AI {
inline bool UnitEfficiencyManager::HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const {
    return m_aiTypes[static_cast<int>(unit)].GetBit(unsigned(aiType)) != 0;
}
}
