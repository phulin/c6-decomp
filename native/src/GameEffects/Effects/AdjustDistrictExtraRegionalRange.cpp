#include "GameEffects/Effects/AdjustDistrictExtraRegionalRange.hpp"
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

// Linux XP2 RVA 0x234a580
const char * AdjustDistrictExtraRegionalRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_RANGE"; }

// Linux XP2 RVA 0x234a590
void AdjustDistrictExtraRegionalRange::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
