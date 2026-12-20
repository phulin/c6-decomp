#include "GameEffects/Effects/AdjustCityHousingFromGreatPeople.hpp"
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

// Linux XP2 RVA 0x2346fb0
const char * AdjustCityHousingFromGreatPeople::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_FROM_GREAT_PEOPLE"; }

// Linux XP2 RVA 0x2346fc0
void AdjustCityHousingFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
