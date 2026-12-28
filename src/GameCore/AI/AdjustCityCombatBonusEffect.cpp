#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityCombatBonusEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityCombatBonusEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bff30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityCombatBonusEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityCombatData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6655, 0x33, 0) CityCombatData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0020
bool AdjustCityCombatBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return false;
    if (!analysis.City) return true;
    const auto* known = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    auto value = ValueManager::CityValue(*known, analysis.Player) * FixedPoint{0.01f};
    value *= FixedPoint{static_cast<const CityCombatData*>(baseData)->m_amount / 10};
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
