#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x251add0
PlayerEraAtLeast::PlayerEraAtLeast(Simulation::Requirements::GameConditions& data)
    : Simulation::Requirements::GameRequirement(data) {}

// Linux XP2 RVA 0x237dfa0
void PlayerEraAtLeast::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
