#include "GameEffects/Effects/AdjustCityHousingFromGreatWorks.hpp"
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

// Linux XP2 RVA 0x2347090
const char * AdjustCityHousingFromGreatWorks::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_FROM_GREAT_WORKS"; }

// Linux XP2 RVA 0x23470a0
void AdjustCityHousingFromGreatWorks::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
