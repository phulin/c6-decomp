#include "GameEffects/Effects/AdjustCityExtraAccumulateSpecificResource.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce8b0
const char * AdjustCityExtraAccumulateSpecificResource::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_ACCUMULATION_SPECIFIC_RESOURCE"; }

// Linux XP2 RVA 0x23ce8c0
void AdjustCityExtraAccumulateSpecificResource::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
