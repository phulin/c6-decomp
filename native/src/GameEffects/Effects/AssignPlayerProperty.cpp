#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235db70
const char * AssignPlayerProperty::GetTypeName() { return "EFFECT_ASSIGN_PLAYER_PROPERTY"; }

// Linux XP2 RVA 0x235db80
void AssignPlayerProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
