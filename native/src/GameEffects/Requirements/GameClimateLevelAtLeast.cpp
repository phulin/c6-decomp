#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

} // namespace GameEffects::Requirements
