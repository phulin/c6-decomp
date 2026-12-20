#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/AdjustPlayerResourceStockpileCapEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4130
GameEffectAnalysis::AnalysisData* AdjustPlayerResourceStockpileCapEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<StockpileData>();
    data->m_amount = amount;
    data->m_resource = ResourceTypes(processor.GetDefinitionIndex("ResourceType",
        Definitions::GetResourceDefinitions(), UINT32_MAX));
    return data.release();
}

// Linux XP2 RVA 0x20d4260
bool AdjustPlayerResourceStockpileCapEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const StockpileData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || !analysis.City) return true;
    if (!analysis.City->m_pCityBuildAI) return false;
    const auto& build = analysis.City->GetCityBuildAI();
    FixedPoint best{};
    const auto consider = [&](const Definition::Resource& resource) {
        for (const auto* unit : resource.GetStrategicUnitCollection())
            best = std::max(best, FixedPoint::FromRaw(build.UnitValue(int(unit->GetCollectionIndex()))));
    };
    const auto& resources = Definitions::GetResourceDefinitions();
    if (data->m_resource != ResourceTypes{-1}) consider(*resources.At(unsigned(data->m_resource)));
    else {
        for (const auto& resource : resources) consider(*resource);
    }
    Simulation::YieldAnalysis::Accumulate(analysis, best.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dfe00
AdjustPlayerResourceStockpileCapEffect::StockpileData::StockpileData() = default;

// Linux XP2 RVA 0x20e2020
AdjustPlayerResourceStockpileCapEffect::StockpileData::~StockpileData() = default;

} // namespace GameCore::AI
