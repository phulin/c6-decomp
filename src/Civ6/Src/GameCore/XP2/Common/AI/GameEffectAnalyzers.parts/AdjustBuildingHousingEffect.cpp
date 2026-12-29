#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustBuildingHousingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3470
GameEffectAnalysis::AnalysisData* AdjustBuildingHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    HousingAdjustmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6313, 0x33, 0) HousingAdjustmentData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d3560
bool AdjustBuildingHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const HousingAdjustmentData*>(baseData);
    if (!data) return false;
    if (analysis.City) {
        const auto& cityAi = analysis.City->GetCityBuildAI();
        const auto& cityGrowth = analysis.City->GetGrowth();
        analysis.ExpectedBonusValue += unsigned(ValueManager::HousingModifierValue(
            cityAi, cityGrowth, analysis.DiscountRate, analysis.City->GetPopulation(),
            data->m_amount, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
