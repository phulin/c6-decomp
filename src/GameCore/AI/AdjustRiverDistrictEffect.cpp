#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustRiverDistrictEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustRiverDistrictEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbc10
GameEffectAnalysis::AnalysisData* AdjustRiverDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustCostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4642, 0x33, 0) AdjustCostData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cbd50
bool AdjustRiverDistrictEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AdjustCostData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto& cityAi = analysis.City->GetCityBuildAI();
    const auto& districtDefs = Definitions::GetDistrictDefinitions();
    FixedPoint bestValue{0};
    for (const auto& district : districtDefs) {
        const DistrictTypes districtType = static_cast<DistrictTypes>(district->GetCollectionIndex());
        const auto* plot = cityAi.GetBestLocationFor(districtType, false);
        if (!plot || !plot->IsRiver()) continue;
        const int curCost = analysis.Player->GetDistricts().GetCost(districtType);
        if (data->m_amount * FixedPoint{curCost} > bestValue)
            bestValue = data->m_amount * FixedPoint{curCost};
    }
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(bestValue, YIELD_PRODUCTION, nullptr),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
