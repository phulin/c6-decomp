#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantCombatAdjacencyEffect.hpp"

#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4e50
GameEffectAnalysis::AnalysisData* GrantCombatAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("Enable", false)) return nullptr;
    auto data = std::make_unique<GrantAdjacencyData>();
    data->m_enable = true;
    return data.release();
}

// Linux XP2 RVA 0x20d4f20
bool GrantCombatAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantAdjacencyData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (!data->m_enable) return true;
    const auto* stats = analysis.Player->GetStats();
    if (!stats) return false;
    const FixedPoint income{stats->GetMilitaryStrength(-1, false)};
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0010
GrantCombatAdjacencyEffect::GrantAdjacencyData::GrantAdjacencyData() = default;

// Linux XP2 RVA 0x20e20e0
GrantCombatAdjacencyEffect::GrantAdjacencyData::~GrantAdjacencyData() = default;

} // namespace GameCore::AI
