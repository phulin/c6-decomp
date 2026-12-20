#include "GameCore/AI/AdjustResourcePowerGovernorEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb990
GameEffectAnalysis::AnalysisData* AdjustResourcePowerGovernorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &ResourcePowerGovernorData::m_amount);
}

// Linux XP2 RVA 0x20cba80
bool AdjustResourcePowerGovernorEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ResourcePowerGovernorData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return false;
    if (!analysis.City) return true;
    const auto& area = analysis.City->GetResources().area;
    for (const auto& fuel : Definitions::GetResource_ConsumptionDefinitions()) {
        if (!fuel || fuel->GetPowerProvided() <= 0) continue;
        const auto* resource = Definitions::GetResourceDefinitions().Find(fuel->GetResourceTypeHash());
        if (!resource) continue;
        if (!area) return false;
        const int type = int(resource->GetCollectionIndex());
        if (area->CountLocalResourceTypes(type, true) <= 0) continue;
        const int count = area->CountLocalResourceTypes(type, true);
        const int power = int(unsigned(count) * unsigned(data->m_amount));
        const auto value = ValueManager::PowerValue(*analysis.Player, *analysis.City, power,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        if (value.raw == Simulation::AICities::invalid_value) return false;
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20ded00
AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData::ResourcePowerGovernorData() = default;

// Linux XP2 RVA 0x20e1870
AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData::~ResourcePowerGovernorData() = default;

} // namespace GameCore::AI
