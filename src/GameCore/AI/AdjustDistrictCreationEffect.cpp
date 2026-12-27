#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictCreationEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictCreationEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6df0
GameEffectAnalysis::AnalysisData* AdjustDistrictCreationEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DistrictCreationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3152, 0x33, 0) DistrictCreationData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_district = DistrictTypes(int(district));
    data->m_improvement = ImprovementTypes(processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
    data->m_yieldFromAppeal = processor.GetBooleanValue("YieldBasedOnAppeal", true);
    data->m_replaceImprovement = processor.GetBooleanValue("MustReplaceImprovement", true);
    return data;
}

// Linux XP2 RVA 0x20c7020
bool AdjustDistrictCreationEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const DistrictCreationData*>(baseData);
    auto cityIt = analysis.Player->GetCities().Begin();
    while (cityIt != analysis.Player->GetCities().End()) {
        const auto* plot = cityIt->GetCityBuildAI().GetBestLocationFor(data->m_district, false);
        if (plot) {
            YieldTypes yield = YieldTypes(-1);
            const int val = analysis.Player->GetDistricts().GetDistrictCreationYield(
                yield, data->m_district, plot);
            if (val > 0) {
                const FixedPoint discounted = ValueManager::DiscountFixedAmount(
                    ValueManager::NormalizeYields(FixedPoint{val}, yield, analysis.Player),
                    FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
                analysis.ExpectedBonusValue += discounted.AsInt();
            }
        }
        ++cityIt;
    }
    return true;
}

} // namespace GameCore::AI
