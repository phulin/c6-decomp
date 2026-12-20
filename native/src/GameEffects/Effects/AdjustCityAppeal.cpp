#include "GameEffects/Effects/AdjustCityAppeal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23462c0
const char * AdjustCityAppeal::GetTypeName() { return "EFFECT_ADJUST_CITY_APPEAL"; }

// Linux XP2 RVA 0x23462d0
void AdjustCityAppeal::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
