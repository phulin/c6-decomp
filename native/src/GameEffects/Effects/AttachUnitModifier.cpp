#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ab6f0
const char * AttachUnitModifier::GetTypeName() { return "EFFECT_ATTACH_UNIT_MODIFIER"; }

// Linux XP2 RVA 0x23ab700
void AttachUnitModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Unit Modifier");
    info.Description("Attach a modifier of the specified ID to the object.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
}

} // namespace GameEffects::Effects
