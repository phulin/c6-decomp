#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictHousingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c55b0
GameEffectAnalysis::AnalysisData* AdjustDistrictHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictHousingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2717, 0x33, 0) DistrictHousingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c56a0
bool AdjustDistrictHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictHousingData*>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;
    const auto& growth = analysis.City->GetGrowth();
    const auto value = ValueManager::HousingModifierValue(analysis.City->GetCityBuildAI(), growth, FixedPoint{analysis.DiscountRate},
        analysis.City->GetPopulation(), data->m_amount, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
