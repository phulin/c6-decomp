#pragma once

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/SurpriseWarEvaluator.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20925f0
inline GameCore::FixedPoint SurpriseWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    return 0;
}

} // namespace GameCore::AI
