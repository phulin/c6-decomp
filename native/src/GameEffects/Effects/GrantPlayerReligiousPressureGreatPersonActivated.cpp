#include "GameEffects/Effects/GrantPlayerReligiousPressureGreatPersonActivated.hpp"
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

// Linux XP2 RVA 0x236beb0
const char * GrantPlayerReligiousPressureGreatPersonActivated::GetTypeName() { return "EFFECT_GRANT_PLAYER_RELIGIOUS_PRESSURE_GREAT_PERSON_ACTIVATED"; }

// Linux XP2 RVA 0x236bec0
void GrantPlayerReligiousPressureGreatPersonActivated::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
