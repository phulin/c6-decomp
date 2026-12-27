#include <algorithm>

#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityYieldModifierEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityYieldModifierEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c34d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityYieldModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2079, 0x33, 0) YieldModifierData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c3600
bool AdjustCityYieldModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.City && (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_yield)) {
        FixedPoint value = ValueManager::NormalizeYields(
            int(unsigned(std::min(analysis.City->GetYield(data->m_yield).AsInt(), 100)) *
                unsigned(data->m_multiplier)) * 0.01f,
            data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            value, analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
        return true;
    }
    return false;
}

} // namespace GameCore::AI
