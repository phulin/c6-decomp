#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2382b50
void PlayerHasHighestScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23830e0
void PlayerHasHighestScore::OnGameTurnIncremented() { Invalidate(); }

// Linux XP2 RVA 0x2382c10
// Linux XP2 RVA 0x2382c70
PlayerHasHighestScore::~PlayerHasHighestScore() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2382b40
const char* PlayerHasHighestScore::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE";
}

} // namespace GameEffects::Requirements
