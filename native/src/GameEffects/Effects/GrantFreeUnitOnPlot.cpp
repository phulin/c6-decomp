#include "GameEffects/Effects/GrantFreeUnitOnPlot.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236b990
bool GameEffects::Effects::GrantFreeUnitOnPlot::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b530
const char * GrantFreeUnitOnPlot::GetTypeName() { return "EFFECT_GRANT_FREE_UNIT_ON_PLOT"; }

// Linux XP2 RVA 0x236b540
void GrantFreeUnitOnPlot::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236b980
bool GrantFreeUnitOnPlot::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects
