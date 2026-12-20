#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2382b50
void PlayerHasHighestScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23830e0
void PlayerHasHighestScore::OnGameTurnIncremented() { Invalidate(); }

} // namespace GameEffects::Requirements
