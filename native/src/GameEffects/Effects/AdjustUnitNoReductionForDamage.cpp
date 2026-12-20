#include "GameEffects/Effects/AdjustUnitNoReductionForDamage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359d00
const char * AdjustUnitNoReductionForDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_REDUCTION_DAMAGE"; }

// Linux XP2 RVA 0x2359d10
void AdjustUnitNoReductionForDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359d20
bool AdjustUnitNoReductionForDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bNoReduction = args.GetBooleanValue("NoReduction", true);
    return true;
}

} // namespace GameEffects::Effects
