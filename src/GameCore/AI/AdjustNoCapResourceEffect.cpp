#include "GameCore/AI/AdjustNoCapResourceEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9970
GameEffectAnalysis::AnalysisData* AdjustNoCapResourceEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9980
bool AdjustNoCapResourceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Player || analysis.Player->GetID() != int(analysis.Opponent) ||
        analysis.Resource == ResourceTypes{-1}) return true;
    const auto* stock = analysis.Player->GetResources();
    if (!stock) return false;
    if (stock->GetResourceAmount(int(analysis.Resource), Simulation::ResourceOwnership::Owned, true) < 2)
        return true;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    FixedPoint best{0};
    for (const auto& [id, city] : cities->GetList()) {
        const auto value = ValueManager::AmenityValue(*analysis.Player, city, 1,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        if (value.raw == Simulation::AICities::invalid_value) return false;
        if (best < value) best = value;
    }
    Simulation::YieldAnalysis::Accumulate(analysis, best.AsInt());
    return true;
}

} // namespace GameCore::AI
