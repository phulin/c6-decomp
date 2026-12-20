#include "GameEffects/Requirements/PlayerHasResourceOwned.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23be400
const char * PlayerHasResourceOwned::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_RESOURCE_OWNED"; }

// Linux XP2 RVA 0x23be410
void PlayerHasResourceOwned::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
