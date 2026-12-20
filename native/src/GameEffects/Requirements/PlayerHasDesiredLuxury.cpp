#include "GameEffects/Requirements/PlayerHasDesiredLuxury.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23811b0
const char * PlayerHasDesiredLuxury::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DESIRED_LUXURY"; }

// Linux XP2 RVA 0x23811c0
void PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
