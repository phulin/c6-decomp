#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237dfa0
void PlayerEraAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237e0f0
// Linux XP2 RVA 0x237e150
PlayerEraAtLeast::~PlayerEraAtLeast() {
    m_OnPlayerChangedEraHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237df90
const char* PlayerEraAtLeast::GetTypeName() {
    return "REQUIREMENT_PLAYER_ERA_AT_LEAST";
}

} // namespace GameEffects::Requirements
