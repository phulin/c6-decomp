#include "GameCore/AI/AdjustUnitChargesEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccff0
GameEffectAnalysis::AnalysisData* AdjustUnitChargesEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &ChargeData::m_amount);
}

// Linux XP2 RVA 0x20cd0e0
bool AdjustUnitChargesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ChargeData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player || Simulation::Builder::GetBuildCharges(*analysis.Unit) <= 0) return true;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    FixedPoint best{0};
    for (const auto& [id, city] : cities->GetList()) {
        if (!city.m_pCityBuildAI) return false;
        const auto& build = city.GetCityBuildAI();
        const int type = build.GetBestImprovementToMake();
        const auto* site = build.GetBestLocationFor(type, -1, false);
        if (type != -1 && site)
            best = std::max(best, FixedPoint::FromRaw(build.ImprovementValue(type, site)));
    }
    if (!(best > FixedPoint{0})) return true;
    const auto income = best * FixedPoint{data->m_amount};
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20deed0
AdjustUnitChargesEffect::ChargeData::ChargeData() = default;

// Linux XP2 RVA 0x20e1970
AdjustUnitChargesEffect::ChargeData::~ChargeData() = default;

} // namespace GameCore::AI
