#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustRiverWonderEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbf20
GameEffectAnalysis::AnalysisData* AdjustRiverWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4399, 0x33, 0) AdjustCostData;
    data->m_amount = float(amount) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20cc060
bool AdjustRiverWonderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AdjustCostData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    const auto& build = analysis.City->GetCityBuildAI();
    FixedPoint best{0};
    for (const auto& row : Definitions::GetBuildingDefinitions()) {
        const auto type = BuildingTypes(row->GetCollectionIndex());
        const auto* plot = build.GetBestLocationFor(type, nullptr, nullptr);
        if (!row->IsRequiresPlacement() || !plot || !plot->IsRiver()) continue;
        const int cost = row->GetCost();
        const auto amount = FixedPoint{cost} * data->m_amount;
        if (amount > best) best = amount;
    }
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto income = ValueManager::NormalizeYields(best, production, nullptr);
    const auto value = ValueManager::DiscountFixedAmount(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
