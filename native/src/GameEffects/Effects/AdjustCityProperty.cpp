#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23476b0
const char * AdjustCityProperty::GetTypeName() { return "EFFECT_ADJUST_CITY_PROPERTY"; }

// Linux XP2 RVA 0x23476c0
void AdjustCityProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
