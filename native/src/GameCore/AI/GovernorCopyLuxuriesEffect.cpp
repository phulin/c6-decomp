#include "GameCore/AI/GovernorCopyLuxuriesEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Resources.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2350
GameCore::AI::GameEffectAnalysis::AnalysisData * GovernorCopyLuxuriesEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

} // namespace GameCore::AI
