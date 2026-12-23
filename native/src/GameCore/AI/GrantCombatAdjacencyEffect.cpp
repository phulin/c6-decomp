#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantCombatAdjacencyEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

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
    const auto* data = static_cast<const GrantAdjacencyData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (!data->m_enable) return true;
    const FixedPoint income{analysis.Player->GetStats().GetMilitaryStrength(static_cast<DomainTypes>(-1), false)};
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
