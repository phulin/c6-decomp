#include "GameCore/AI/GrantCombatAdjacencyEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4e50
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantCombatAdjacencyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    if (!processor.GetBooleanValue("Enable", false)) return nullptr;
    auto data = std::make_unique<GrantAdjacencyData>();
    data->m_enable = true;
    return data.release();
}

} // namespace GameCore::AI
