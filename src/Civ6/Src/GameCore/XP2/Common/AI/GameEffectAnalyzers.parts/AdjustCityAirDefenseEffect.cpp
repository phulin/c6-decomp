#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityAirDefenseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf170
GameEffectAnalysis::AnalysisData* AdjustCityAirDefenseEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AirDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        851, 0x33, 0) AirDefenseData;
    data->m_amount = amount / 100;
    return data;
}

// Linux XP2 RVA 0x20bf2b0
bool AdjustCityAirDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (!analysis.City) return true;
    const auto* known = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    const auto cityValue = ValueManager::CityValue(*known, analysis.Player);
    analysis.ExpectedBonusValue += unsigned((cityValue * FixedPoint{0.01f}).AsInt());
    return true;
}

} // namespace GameCore::AI
