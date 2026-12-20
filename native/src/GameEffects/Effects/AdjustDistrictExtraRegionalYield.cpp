#include "GameEffects/Effects/AdjustDistrictExtraRegionalYield.hpp"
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

// Linux XP2 RVA 0x234a660
const char * AdjustDistrictExtraRegionalYield::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_YIELD"; }

// Linux XP2 RVA 0x234a670
void AdjustDistrictExtraRegionalYield::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
