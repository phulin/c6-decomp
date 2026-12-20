#include "GameEffects/Requirements/GameVictoryEnabled.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a9f0
const char * GameVictoryEnabled::GetTypeName() { return "REQUIREMENT_GAME_VICTORY_ENABLED"; }

// Linux XP2 RVA 0x237aa00
void GameVictoryEnabled::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
