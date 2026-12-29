#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
inline void GameCore::AI::VictoryStrategy::BeginTurn() {
    this->m_isDone = false;
}
namespace GameCore::AI {
inline FixedPointT<8> VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    return m_pseudoYieldPriorities[static_cast<std::int64_t>(yield)];
}
}
namespace GameCore::AI {
inline FixedPointT<8> VictoryStrategy::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorities[static_cast<std::int64_t>(yield)];
}
}
