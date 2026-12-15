#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2530d30
PlayerIsSuzerainOfX::PlayerIsSuzerainOfX(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::EnvoyQueries& envoys)
    : Simulation::Requirements::EnvoyRequirement(std::move(queries), envoys) {}

// Linux XP2 RVA 0x2386cc0
void PlayerIsSuzerainOfX::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
