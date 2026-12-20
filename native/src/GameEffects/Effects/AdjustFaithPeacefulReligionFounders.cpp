#include "GameEffects/Effects/AdjustFaithPeacefulReligionFounders.hpp"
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

// Linux XP2 RVA 0x234bf70
const char * AdjustFaithPeacefulReligionFounders::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAITH_PEACEFUL_FOUNDERS"; }

// Linux XP2 RVA 0x234bf80
void AdjustFaithPeacefulReligionFounders::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
