#include "GameEffects/Requirements/PlayerHasResourceVisibility.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2384ed0
const char * PlayerHasResourceVisibility::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_VISIBILITY"; }

// Linux XP2 RVA 0x2384ee0
void PlayerHasResourceVisibility::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
