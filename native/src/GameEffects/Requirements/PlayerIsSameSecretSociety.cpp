#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bfa30
const char * PlayerIsSameSecretSociety::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23bfa40
void PlayerIsSameSecretSociety::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bfb60
// Linux XP2 RVA 0x23bfbe0
PlayerIsSameSecretSociety::~PlayerIsSameSecretSociety() {
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
