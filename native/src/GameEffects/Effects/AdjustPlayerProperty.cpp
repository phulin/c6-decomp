#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234fa80
const char * AdjustPlayerProperty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PROPERTY"; }

// Linux XP2 RVA 0x234fa90
void AdjustPlayerProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
