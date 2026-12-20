#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/AdjustBuildingYieldForDistrictEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/District/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bed20
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldForDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (district == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<DistrictYieldData>();
    data->m_amount = float(amount) * 0.01f;
    data->m_district = DistrictTypes(int(district));
    data->m_yield = YieldTypes(int(yield));
    return data.release();
}

// Linux XP2 RVA 0x20beef0
bool AdjustBuildingYieldForDistrictEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictYieldData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (!analysis.City) return true;
    const auto& city = *analysis.City;
    int type;
    if (analysis.DistrictInstance) {
        type = analysis.DistrictInstance->GetType();
    } else {
        const auto* districts = city.GetDistricts().production;
        const auto* district = districts ? districts->GetDistrict(int(data->m_district), true) : nullptr;
        if (!district) return true;
        type = district->GetType();
    }
    const auto* definition = Definitions::GetDistrictDefinitions().At(type);
    const auto& replaces = definition->GetReplacesCollection();
    if (replaces.GetCount()) definition = replaces.At(0)->GetBaseDistrictReference();

    const auto* catalog = city.queue.effects.buildings;
    for (const auto* building : definition->GetBuildingCollectionReference()) {
        const int index = int(building->GetCollectionIndex());
        if (!catalog || !catalog->player || !catalog->player->CanEverConstruct(index)) continue;
        int amount = 0;
        for (const auto* change : building->GetYieldChanges()) {
            if (change->GetYieldReference()->GetCollectionIndex() == unsigned(data->m_yield))
                amount = int(unsigned(amount) + unsigned(change->GetYieldChange()));
        }
        const auto income = ValueManager::NormalizeYields(data->m_amount * FixedPoint{amount}, data->m_yield,
                                                          analysis.Player);
        auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
        if (!city.GetBuildings().HasBuilding(index)) value *= FixedPoint{0.5f};
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20dd8f0
AdjustBuildingYieldForDistrictEffect::DistrictYieldData::DistrictYieldData() = default;

// Linux XP2 RVA 0x20e0db0
AdjustBuildingYieldForDistrictEffect::DistrictYieldData::~DistrictYieldData() = default;

} // namespace GameCore::AI
