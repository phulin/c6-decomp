#include "GameCore/AI/AdjustNoCapResourceEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "au/GameCore/AI/AdjustNoCapResourceEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9970
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoCapResourceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9980
bool AdjustNoCapResourceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (analysis.Player && analysis.Player->GetID() == analysis.Opponent &&
        analysis.Resource != ResourceTypes::NO_RESOURCE) {
        const int numResources = analysis.Player->GetResources().GetResourceAmount(
            analysis.Resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
        if (numResources >= 2) {
            FixedPoint income(0);
            for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
                const FixedPoint cityIncome = ValueManager::AmenityValue(
                    *analysis.Player, city, 1, FixedPoint{analysis.DiscountRate},
                    analysis.StartTurn, analysis.TimeHorizon);
                income = income < cityIncome ? cityIncome : income;
            }
            analysis.ExpectedBonusValue += income.AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI
