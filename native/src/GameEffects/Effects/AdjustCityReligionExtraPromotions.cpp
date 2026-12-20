#include "GameEffects/Effects/AdjustCityReligionExtraPromotions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347980
const char * AdjustCityReligionExtraPromotions::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_EXTRA_PROMOTIONS"; }

// Linux XP2 RVA 0x2347990
void AdjustCityReligionExtraPromotions::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
