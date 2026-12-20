#include "GameEffects/Requirements/TeamHasHighestScore.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23932b0
const char * TeamHasHighestScore::GetTypeName() { return "REQUIREMENT_TEAM_HAS_HIGHEST_SCORE"; }

// Linux XP2 RVA 0x23932c0
void TeamHasHighestScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2393ad0
void TeamHasHighestScore::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x2393470
// Linux XP2 RVA 0x2393520
TeamHasHighestScore::~TeamHasHighestScore() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnGameTurnStartedEventHandle.Unsubscribe();
    m_OnGameTurnEndedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
