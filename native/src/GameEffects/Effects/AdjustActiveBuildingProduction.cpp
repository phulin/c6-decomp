#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23446f0
const char * AdjustActiveBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_ACTIVE_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344700
void AdjustActiveBuildingProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
