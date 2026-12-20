#include "GameEffects/Requirements/PlayerHasCompStompVictory.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380460
void PlayerHasCompStompVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380dc0
void PlayerHasCompStompVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2380dd0
void PlayerHasCompStompVictory::OnCityConquered() { Invalidate(); }

// Linux XP2 RVA 0x2380800
// Linux XP2 RVA 0x2380880
PlayerHasCompStompVictory::~PlayerHasCompStompVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2380450
const char* PlayerHasCompStompVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY";
}

} // namespace GameEffects::Requirements
