#include "GameEffects/Effects/AdjustUnitCannotAttack.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355b10
const char * AdjustUnitCannotAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_CANNOT_ATTACK"; }

// Linux XP2 RVA 0x2355b20
void AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355b30
bool AdjustUnitCannotAttack::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Disable = args.GetBooleanValue("Disable", false);
    return true;
}

} // namespace GameEffects::Effects
