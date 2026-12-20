#include "GameEffects/Requirements/GameTurnMaxReached.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a720
const char * GameTurnMaxReached::GetTypeName() { return "REQUIREMENT_GAME_TURN_MAX_REACHED"; }

// Linux XP2 RVA 0x237a730
void GameTurnMaxReached::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a9d0
GameEffects::RequirementState GameTurnMaxReached::Test() {
    return IsTurnLimitReached();
}

// Linux XP2 RVA 0x237a9e0
void GameTurnMaxReached::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x237a950
// Linux XP2 RVA 0x237a9b0
GameTurnMaxReached::~GameTurnMaxReached() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
