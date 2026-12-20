#include "GameEffects/Effects/AdjustUnitMilitaryFormation.hpp"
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

// Linux XP2 RVA 0x23597e0
bool GameEffects::Effects::AdjustUnitMilitaryFormation::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23596e0
const char * AdjustUnitMilitaryFormation::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_FORMATION"; }

// Linux XP2 RVA 0x23596f0
void AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23597d0
bool AdjustUnitMilitaryFormation::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects
