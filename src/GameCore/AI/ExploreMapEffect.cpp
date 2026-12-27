#include "FixedPointT.inl"
#include "GameCore/AI/ExploreMapEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/ExploreMapEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1b90
GameCore::AI::GameEffectAnalysis::AnalysisData * ExploreMapEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d1ba0
bool ExploreMapEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData*, AiMapChanges&) const {
    if (analysis.Player) {
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            FixedPoint{analysis.Player->GetTargets().NumUnrevealedTiles()},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            FixedPoint{analysis.Player->GetTargets().NumNotVisibleTiles() * 0.5f},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
