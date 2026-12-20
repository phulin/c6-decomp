#include "GameCore/AI/RecommissionReactorEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Religion.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d16c0
GameCore::AI::GameEffectAnalysis::AnalysisData * RecommissionReactorEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

} // namespace GameCore::AI
