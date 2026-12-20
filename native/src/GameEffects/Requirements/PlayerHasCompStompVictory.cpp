#include "GameEffects/Requirements/PlayerHasCompStompVictory.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380460
void PlayerHasCompStompVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380dc0
void PlayerHasCompStompVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2380dd0
void PlayerHasCompStompVictory::OnCityConquered() { Invalidate(); }

} // namespace GameEffects::Requirements
