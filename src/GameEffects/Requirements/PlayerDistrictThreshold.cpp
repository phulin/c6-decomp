#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25be4d0
PlayerDistrictThreshold::PlayerDistrictThreshold(
    Simulation::Requirements::PlayerQueries queries)
    : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x23b9b10
void PlayerDistrictThreshold::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
