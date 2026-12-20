#include "GameEffects/Requirements/TeamHasAncientRivalsVictory.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23922b0
void TeamHasAncientRivalsVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23932a0
void TeamHasAncientRivalsVictory::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements
