#include "GameEffects/Effects/AdjustUnitBuildCharges.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355890
const char * AdjustUnitBuildCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_BUILD_CHARGES"; }

// Linux XP2 RVA 0x23558a0
void AdjustUnitBuildCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
