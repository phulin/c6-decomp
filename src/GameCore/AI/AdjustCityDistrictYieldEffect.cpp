#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityDistrictYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityDistrictYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3c50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityDistrictYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    DistrictYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2235, 0x33, 0) DistrictYieldData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c42b0
bool AdjustCityDistrictYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const int count = analysis.City->GetDistricts().GetNumDistricts(true, true, true, false, false);
    // At zero rate XP2 branches to the final add with the count still in eax.
    if (analysis.DiscountRate == 0.0f) {
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(count));
    } else {
        const int total = int(unsigned(count) * unsigned(data->m_amount));
        const auto stream = ValueManager::NormalizeYields(FixedPoint{total}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI
