#include "GameCore/AI/AdjustDistrictYieldAppealEffect.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5770
GameEffectAnalysis::AnalysisData* AdjustDistrictYieldAppealEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("YieldChange", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const int requiredAppeal = FixedPoint::FromRaw(processor.GetNumericValue("RequiredAppeal", 0)).AsInt();
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto data = std::make_unique<YieldModifierData>();
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_requiredAppeal = requiredAppeal;
    return data.release();
}

// Linux XP2 RVA 0x20c5900
bool AdjustDistrictYieldAppealEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    const auto qualifies = [&](const Map::Plot::Instance* plot) {
        return plot && plot->terrain.world.build.yields.GetAppeal(plot->plot) >= data->m_requiredAppeal;
    };
    if (analysis.DistrictInstance) {
        const auto* map = Context::Globals::GetMap();
        const auto* cell = map ? analysis.DistrictInstance->GetPlot(map->grid) : nullptr;
        if (cell && qualifies(map->BorrowPlot(cell->index))) {
            Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{data->m_amount}, data->m_yield);
            return true;
        }
    }
    if (qualifies(analysis.Plot)) {
        analysis.Yield = data->m_yield;
        Simulation::YieldAnalysis::Accumulate(analysis, data->m_amount);
    }
    return true;
}

// Linux XP2 RVA 0x20de610
AdjustDistrictYieldAppealEffect::YieldModifierData::YieldModifierData() = default;

// Linux XP2 RVA 0x20e1410
AdjustDistrictYieldAppealEffect::YieldModifierData::~YieldModifierData() = default;

} // namespace GameCore::AI
