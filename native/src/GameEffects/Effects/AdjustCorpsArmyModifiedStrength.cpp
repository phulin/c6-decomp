#include "GameEffects/Effects/AdjustCorpsArmyModifiedStrength.hpp"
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

// Linux XP2 RVA 0x23a4190
const char * AdjustCorpsArmyModifiedStrength::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_MODIFIED_STRENGTH"; }

// Linux XP2 RVA 0x23a41a0
void AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
