#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantYieldFromYieldRateEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6800
GameEffectAnalysis::AnalysisData* GrantYieldFromYieldRateEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Multiplier", 0).AsInt();
    const auto granted = processor.GetDefinitionIndex("YieldToGrant", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto based = processor.GetDefinitionIndex("YieldToBaseOn", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || granted == UINT32_MAX || based == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7312, 0x33, 0) GrantYieldData;
    data->m_multiplier = amount;
    data->m_yieldGranted = YieldTypes(granted);
    data->m_yieldBased = YieldTypes(based);
    return data;
}

// Linux XP2 RVA 0x20d6980
bool GrantYieldFromYieldRateEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.Player) {
        const auto* data = static_cast<const GrantYieldData*>(baseData);
        FixedPoint expectedAmount = analysis.Player->GetYieldRate(data->m_yieldBased) * data->m_multiplier;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(expectedAmount, data->m_yieldGranted, analysis.Player),
            analysis.DiscountRate, analysis.StartTurn).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
