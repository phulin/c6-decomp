#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPolicyAmenityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca6a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PolicyAmenityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3988, 0x33, 0) PolicyAmenityData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca790
bool AdjustPolicyAmenityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyAmenityData*>(baseData);
    if (!data || !analysis.City) return false;
    analysis.ExpectedBonusValue += unsigned(ValueManager::AmenityValue(
        *analysis.Player, *analysis.City, data->m_amount, analysis.DiscountRate,
        analysis.StartTurn, analysis.TimeHorizon).AsInt());
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPolicyHousingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca820
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PolicyHousingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4016, 0x33, 0) PolicyHousingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca910
bool AdjustPolicyHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyHousingData*>(baseData);
    if (!data || !analysis.City) return false;
    // XP2 passes the signed comparison result as the housing increment.
    analysis.ExpectedBonusValue += unsigned(ValueManager::HousingModifierValue(
        analysis.City->GetCityBuildAI(), analysis.City->GetGrowth(), analysis.DiscountRate,
        analysis.City->GetPopulation(), data->m_amount > 0, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    return true;
}

} // namespace GameCore::AI
