#pragma once

#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::AI::GreatWorkScores {

inline FixedPoint tourism(int amount, const Player::Instance* player) {
    const auto type = PseudoYieldTypes(ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM"));
    return ValueManager::NormalizePseudoYields(FixedPoint{amount}, type, player, PlayerTypes{-1});
}

inline void addYields(FixedPoint& score, const Definition::GreatWork& work,
                      const Player::Instance* player, FixedPoint factor = FixedPoint{1}) {
    for (const auto* change : work.GetYieldChanges()) {
        if (!change) continue;
        const auto type = YieldTypes(change->GetYieldReference()->GetCollectionIndex());
        score += ValueManager::NormalizeYields(FixedPoint{change->GetYieldChange()}, type, player) * factor;
    }
}

} // namespace GameCore::AI::GreatWorkScores
