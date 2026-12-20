#include "GameEffects/Effects/AdjustCityGoldFromCitizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2d50
const char * AdjustCityGoldFromCitizens::GetTypeName() { return "EFFECT_ADJUST_CITY_GOLD_FROM_CITIZENS"; }

// Linux XP2 RVA 0x23a2d60
void AdjustCityGoldFromCitizens::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
