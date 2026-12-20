#include "GameEffects/Requirements/PlayerHasHighestRankInAnyVictory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bdd40
void PlayerHasHighestRankInAnyVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23be0f0
void PlayerHasHighestRankInAnyVictory::OnGameTurnIncremented() { Invalidate(); }

} // namespace GameEffects::Requirements
