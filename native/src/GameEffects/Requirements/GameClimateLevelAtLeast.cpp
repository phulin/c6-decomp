#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Climate/Manager.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2530
void GameClimateLevelAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2680
// Linux XP2 RVA 0x23f26e0
GameClimateLevelAtLeast::~GameClimateLevelAtLeast() {
    m_OnGameTurnStarted.Unsubscribe();
}

// Linux XP2 RVA 0x23f2520
const char* GameClimateLevelAtLeast::GetTypeName() {
    return "REQUIREMENT_GAME_CLIMATE_CHANGE_LEVEL_AT_LEAST";
}

// Linux XP2 RVA 0x23f2700
RequirementState GameClimateLevelAtLeast::Test() {
    return GameCore::Game::Climate::Manager::Get().GetClimateChangeLevel() >= m_iClimateLevel
        ? RequirementState::AlwaysMet : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f2730
void GameClimateLevelAtLeast::OnTurnStarted() {
    if (GameCore::Game::Climate::Manager::Get().GetClimateChangeLevel() >= m_iClimateLevel) Invalidate();
}

} // namespace GameEffects::Requirements
