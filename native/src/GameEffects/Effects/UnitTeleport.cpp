#include "GameEffects/Effects/UnitTeleport.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371ca0
const char * UnitTeleport::GetTypeName() { return "EFFECT_UNIT_TELEPORT"; }

// Linux XP2 RVA 0x2371cb0
void UnitTeleport::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
