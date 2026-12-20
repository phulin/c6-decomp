#include "GameCore/AI/AdjustUnitAttackWallEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdaa0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitAttackWallEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<AttackData>();
    data->m_enable = processor.GetBooleanValue("Enable", true);
    return data.release();
}

} // namespace GameCore::AI
