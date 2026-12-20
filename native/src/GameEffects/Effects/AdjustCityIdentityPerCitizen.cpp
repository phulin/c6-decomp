#include "GameEffects/Effects/AdjustCityIdentityPerCitizen.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2ff0
const char * AdjustCityIdentityPerCitizen::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_CITIZEN"; }

// Linux XP2 RVA 0x23a3000
void AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
