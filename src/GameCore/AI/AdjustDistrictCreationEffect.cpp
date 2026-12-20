#include "GameCore/AI/AdjustDistrictCreationEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6df0
GameEffectAnalysis::AnalysisData* AdjustDistrictCreationEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    auto data = std::make_unique<DistrictCreationData>();
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_district = DistrictTypes(int(district));
    data->m_improvement = ImprovementTypes(processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
    data->m_yieldFromAppeal = processor.GetBooleanValue("YieldBasedOnAppeal", true);
    data->m_replaceImprovement = processor.GetBooleanValue("MustReplaceImprovement", true);
    return data.release();
}

// Linux XP2 RVA 0x20c7020
bool AdjustDistrictCreationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictCreationData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* districts = analysis.Player->GetDistricts();
    const auto* map = Context::Globals::GetMap();
    for (const auto& [id, city] : analysis.Player->GetCities()->GetList()) {
        if (!city.m_pCityBuildAI || !city.queue.effects.districts) continue;
        const auto* site = city.GetCityBuildAI().GetBestLocationFor(data->m_district, false);
        if (!site || !map || !districts) continue;
        const auto* plot = map->BorrowPlot(site->index);
        if (!plot) continue;
        YieldTypes yield{-1};
        const int amount = districts->GetDistrictCreationYield(yield, data->m_district, plot);
        if (amount <= 0) continue;
        const auto income = ValueManager::NormalizeYields(FixedPoint{amount}, yield, analysis.Player);
        const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20de8b0
AdjustDistrictCreationEffect::DistrictCreationData::DistrictCreationData() = default;

// Linux XP2 RVA 0x20e1550
AdjustDistrictCreationEffect::DistrictCreationData::~DistrictCreationData() = default;

} // namespace GameCore::AI
