#include "GameEffects/Effects/AdjustModifiedFreePowerInCity.hpp"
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

// Linux XP2 RVA 0x23d1ea0
bool GameEffects::Effects::AdjustModifiedFreePowerInCity::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1dc0
const char * AdjustModifiedFreePowerInCity::GetTypeName() { return "EFFECT_ADJUST_MODIFIED_FREE_POWER_IN_CITY"; }

// Linux XP2 RVA 0x23d1dd0
void AdjustModifiedFreePowerInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
