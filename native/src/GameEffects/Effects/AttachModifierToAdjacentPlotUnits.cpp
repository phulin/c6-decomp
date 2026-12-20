#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23ab230
bool GameEffects::Effects::AttachModifierToAdjacentPlotUnits::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aad10
const char * AttachModifierToAdjacentPlotUnits::GetTypeName() { return "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_ADJACENT_PLOT_UNITS"; }

// Linux XP2 RVA 0x23aad20
void AttachModifierToAdjacentPlotUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier to Adjacent Plots");
    info.Description("Attach a permanent modifier of the specified ID to the units around the provided plot.");
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
}

// Linux XP2 RVA 0x23ab220
bool AttachModifierToAdjacentPlotUnits::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects
