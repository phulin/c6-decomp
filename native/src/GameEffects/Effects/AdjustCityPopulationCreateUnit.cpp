#include "GameEffects/Effects/AdjustCityPopulationCreateUnit.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf0e0
const char * AdjustCityPopulationCreateUnit::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION_UNIT_CREATED"; }

// Linux XP2 RVA 0x23cf0f0
void AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
