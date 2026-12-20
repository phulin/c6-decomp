#include "GameCore/AI/AdjustNoCapResourceEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Resources.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9970
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoCapResourceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

} // namespace GameCore::AI
