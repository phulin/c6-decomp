#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictBaseYieldEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5a50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictBaseYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2800, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5b80
bool AdjustDistrictBaseYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance) {
        const auto income = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                                  analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    } else if (analysis.Plot) {
        analysis.Yield = data->m_yield;
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(data->m_amount));
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictYieldChangeEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5c50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictYieldChangeEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2837, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5d80
bool AdjustDistrictYieldChangeEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance) {
        const auto stream = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictYieldModifierEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5e90
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictYieldModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2873, 0x33, 0) YieldModifierData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5fc0
bool AdjustDistrictYieldModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (!analysis.DistrictInstance) return true;
    const int current = analysis.DistrictInstance->GetYield(data->m_yield);
    const auto stream = ValueManager::NormalizeYields(FixedPoint{float(current) * (float(data->m_multiplier) * 0.01f)}, data->m_yield, nullptr);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
