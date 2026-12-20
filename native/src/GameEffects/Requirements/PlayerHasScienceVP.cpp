#include "GameEffects/Requirements/PlayerHasScienceVP.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3390
void PlayerHasScienceVP::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f3600
// Linux XP2 RVA 0x23f3660
PlayerHasScienceVP::~PlayerHasScienceVP() {
    m_OnScienceVPEarnedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f3380
const char* PlayerHasScienceVP::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS";
}

} // namespace GameEffects::Requirements
