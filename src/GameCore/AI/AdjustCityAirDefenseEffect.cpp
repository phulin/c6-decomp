#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityAirDefenseEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const auto* known = knowledge.GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    const auto cityValue = ValueManager::CityValue(*known, analysis.Player);
    analysis.ExpectedBonusValue += unsigned((cityValue * FixedPoint{0.01f}).AsInt());
    return true;
}

} // namespace GameCore::AI
