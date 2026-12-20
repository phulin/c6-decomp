#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23ab6e0
bool GameEffects::Effects::AttachModifierPlotUnitsEffect::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ab240
const char * AttachModifierPlotUnitsEffect::GetTypeName() { return "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_PLOT_UNITS"; }

// Linux XP2 RVA 0x23ab250
void AttachModifierPlotUnitsEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Modifier");
    info.Description("Attach a modifier of the specified ID to units in the supplied plot.");
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
}

// Linux XP2 RVA 0x23ab6d0
bool AttachModifierPlotUnitsEffect::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects
