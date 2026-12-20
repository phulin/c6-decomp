#include "GameCore/AI/GovernorCopyStrategicsEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Resources.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d24b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GovernorCopyStrategicsEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

} // namespace GameCore::AI
