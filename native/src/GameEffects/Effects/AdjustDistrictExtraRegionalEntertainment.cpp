#include "GameEffects/Effects/AdjustDistrictExtraRegionalEntertainment.hpp"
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

// Linux XP2 RVA 0x234a4a0
const char * AdjustDistrictExtraRegionalEntertainment::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_ENTERTAINMENT"; }

// Linux XP2 RVA 0x234a4b0
void AdjustDistrictExtraRegionalEntertainment::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
