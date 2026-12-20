#include "GameCore/AI/AdjustBanResourceEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Resources.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e0c10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBanResourceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

} // namespace GameCore::AI
