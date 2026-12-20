#include "GameCore/AI/AdjustCityExtraAccumulationEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0830
GameEffectAnalysis::AnalysisData* AdjustCityExtraAccumulationEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &CityAccumulationData::m_amount);
}

// Linux XP2 RVA 0x20c0920
bool AdjustCityExtraAccumulationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityAccumulationData*>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;
    const auto& area = analysis.City->GetResources().area;
    for (const auto& row : Definitions::GetResourceDefinitions()) {
        if (Simulation::GrowthPlots::GetResourceClassTypeHash(*row) != 0xc163880au) continue;
        if (!area) return false;
        const int type = int(row->GetCollectionIndex());
        if (area->CountLocalResourceTypes(type, false) <= 0) continue;
        const int count = area->CountLocalResourceTypes(type, false);
        const int gain = int(unsigned(count) * unsigned(data->m_amount));
        const auto value = ValueManager::GainResourceValue(*analysis.Player, ResourceTypes{type}, gain,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20ddc40
AdjustCityExtraAccumulationEffect::CityAccumulationData::CityAccumulationData() = default;

// Linux XP2 RVA 0x20e0f10
AdjustCityExtraAccumulationEffect::CityAccumulationData::~CityAccumulationData() = default;

} // namespace GameCore::AI
