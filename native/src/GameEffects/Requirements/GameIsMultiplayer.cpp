#include "GameEffects/Requirements/GameIsMultiplayer.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a320
const char * GameIsMultiplayer::GetTypeName() { return "REQUIREMENT_GAME_IS_MULTIPLAYER"; }

// Linux XP2 RVA 0x237a330
void GameIsMultiplayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a340
bool GameIsMultiplayer::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

} // namespace GameEffects::Requirements
