#include "GameEffects/Effects/AdjustCityIdentityPressure.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3250
const char * AdjustCityIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a3260
void AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
