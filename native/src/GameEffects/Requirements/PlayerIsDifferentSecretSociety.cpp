#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf2c0
const char * PlayerIsDifferentSecretSociety::GetTypeName() { return "REQUIREMENT_PLAYER_IS_DIFFERENT_SECRET_SOCIETY"; }

// Linux XP2 RVA 0x23bf2d0
void PlayerIsDifferentSecretSociety::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bf460
// Linux XP2 RVA 0x23bf510
PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety() {
    m_OnPlayerDiscoveredSecretSocietyHandle.Unsubscribe();
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
