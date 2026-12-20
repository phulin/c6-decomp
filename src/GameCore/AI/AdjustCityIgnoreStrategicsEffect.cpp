#include "GameCore/AI/AdjustCityIgnoreStrategicsEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Player/Resources.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1300
GameEffectAnalysis::AnalysisData* AdjustCityIgnoreStrategicsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Ignore", false);
    if (!amount) return nullptr;
    auto data = std::make_unique<IgnoreData>();
    data->m_shouldIgnore = amount;
    return data.release();
}

// Linux XP2 RVA 0x20c13d0
bool AdjustCityIgnoreStrategicsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return true;
    const FixedPoint rate{analysis.DiscountRate};
    for (const auto& resource : Definitions::GetResourceDefinitions()) {
        const auto type = ResourceTypes(resource->GetCollectionIndex());
        if (!Definition::Utility::IsResourceStrategic(type)) continue;
        if (!analysis.Player->GetResources()) return false;
        const auto gain = ValueManager::GainResourceValue(*analysis.Player, type, 1, rate,
                                                         analysis.StartTurn, analysis.TimeHorizon);
        if (gain <= FixedPoint{0}) continue;
        const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
        if (!analysis.City->HasCityBuildAI() || production == YieldTypes{-1}) return false;
        const auto amount = analysis.City->GetCityBuildAI().GetCityYield(production);
        const auto income = ValueManager::NormalizeYields(amount, production, analysis.Player);
        const auto value = ValueManager::DiscountTimedIncomeStream(income, rate, analysis.StartTurn, analysis.TimeHorizon);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20ddd40
AdjustCityIgnoreStrategicsEffect::IgnoreData::IgnoreData() = default;

// Linux XP2 RVA 0x20e0ff0
AdjustCityIgnoreStrategicsEffect::IgnoreData::~IgnoreData() = default;

} // namespace GameCore::AI
