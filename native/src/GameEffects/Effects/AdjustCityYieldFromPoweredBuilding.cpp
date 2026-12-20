#include "GameEffects/Effects/AdjustCityYieldFromPoweredBuilding.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf5d0
const char * AdjustCityYieldFromPoweredBuilding::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_FROM_POWERED_BUILDING"; }

// Linux XP2 RVA 0x23cf5e0
void AdjustCityYieldFromPoweredBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
