#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

namespace GameEffects::Requirements {

void PlayerHasImprovement::Bind(Simulation::Requirements::ImprovementConditions& data) { data_ = &data; }

// Linux XP2 RVA 0x2383190
void PlayerHasImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
