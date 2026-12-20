#include "GameEffects/Effects/StealPopOnPlotToCreateUnit.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2371680
bool GameEffects::Effects::StealPopOnPlotToCreateUnit::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371170
const char * StealPopOnPlotToCreateUnit::GetTypeName() { return "EFFECT_STEAL_POP_ON_PLOT_TO_CREATE_UNIT"; }

// Linux XP2 RVA 0x2371180
void StealPopOnPlotToCreateUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2371670
bool StealPopOnPlotToCreateUnit::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects
