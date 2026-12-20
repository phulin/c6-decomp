#include "GameEffects/Effects/AdjustBuildingHousing.hpp"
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

// Linux XP2 RVA 0x2344ea0
const char * AdjustBuildingHousing::GetTypeName() { return "EFFECT_ADJUST_BUILDING_HOUSING"; }

// Linux XP2 RVA 0x2344eb0
void AdjustBuildingHousing::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
