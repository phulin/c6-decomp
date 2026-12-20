#include "GameEffects/Effects/AddReligiousBuildingMultiplier.hpp"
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

// Linux XP2 RVA 0x23445e0
bool GameEffects::Effects::AddReligiousBuildingMultiplier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344490
const char * AddReligiousBuildingMultiplier::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BUILDING_MULTIPLIER"; }

// Linux XP2 RVA 0x23444a0
void AddReligiousBuildingMultiplier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
