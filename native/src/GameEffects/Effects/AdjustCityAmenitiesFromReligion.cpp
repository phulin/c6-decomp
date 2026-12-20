#include "GameEffects/Effects/AdjustCityAmenitiesFromReligion.hpp"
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

// Linux XP2 RVA 0x23461e0
const char * AdjustCityAmenitiesFromReligion::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION"; }

// Linux XP2 RVA 0x23461f0
void AdjustCityAmenitiesFromReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
