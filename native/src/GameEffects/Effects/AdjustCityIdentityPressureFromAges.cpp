#include "GameEffects/Effects/AdjustCityIdentityPressureFromAges.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3370
const char * AdjustCityIdentityPressureFromAges::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE_FROM_AGES"; }

// Linux XP2 RVA 0x23a3380
void AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
