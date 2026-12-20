#include "GameEffects/Effects/AdjustUnitOwner.hpp"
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

// Linux XP2 RVA 0x2359f60
bool GameEffects::Effects::AdjustUnitOwner::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359ec0
const char * AdjustUnitOwner::GetTypeName() { return "EFFECT_ADJUST_UNIT_OWNER"; }

// Linux XP2 RVA 0x2359ed0
void AdjustUnitOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
