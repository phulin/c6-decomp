#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustFullAccessStrategicEffect.hpp"

#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8cc0
GameEffectAnalysis::AnalysisData* AdjustFullAccessStrategicEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool access = processor.GetBooleanValue("Access", true);
    auto data = std::make_unique<FullAccessData>();
    data->m_Access = access;
    return data.release();
}

// Linux XP2 RVA 0x20d8d80
bool AdjustFullAccessStrategicEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const FullAccessData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    for (const auto& row : Definitions::GetResourceDefinitions()) {
        if (Simulation::GrowthPlots::GetResourceClassTypeHash(*row) != Utilities::MakeHash("RESOURCECLASS_STRATEGIC"))
            continue;
        if (!analysis.Player->GetResources()) return false;
        const auto gain = ValueManager::GainResourceValue(*analysis.Player, ResourceTypes(row->GetCollectionIndex()),
            data->m_Access ? 1 : -1, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        const auto value = ValueManager::DiscountFixedAmount(FixedPoint{gain.AsInt()},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20e06b0
AdjustFullAccessStrategicEffect::FullAccessData::FullAccessData() = default;

// Linux XP2 RVA 0x20e28b0
AdjustFullAccessStrategicEffect::FullAccessData::~FullAccessData() = default;

} // namespace GameCore::AI
