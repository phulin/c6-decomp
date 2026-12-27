#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantCombatAdjacencyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "au/GameCore/AI/GrantCombatAdjacencyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4e50
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantCombatAdjacencyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantAdjacencyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Enable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6804, 0x33, 0) GrantAdjacencyData;
    data->m_enable = value;
    return data;
}

// Linux XP2 RVA 0x20d4f20
bool GrantCombatAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const GrantAdjacencyData*>(baseData);
    if (data->m_enable && analysis.Player) {
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            analysis.Player->GetStats().GetMilitaryStrength(DomainTypes::NO_DOMAIN, false),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
