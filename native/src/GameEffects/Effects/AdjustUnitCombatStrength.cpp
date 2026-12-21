#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitCombatStrength.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355e40
const char * AdjustUnitCombatStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_STRENGTH"; }

// Linux XP2 RVA 0x2355e50
void AdjustUnitCombatStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355e60
bool AdjustUnitCombatStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    const auto type = args.GetStringValue("Type", "");
    if (type == "MELEE") m_eType = StrengthTypes::MELEE;
    else if (type == "RANGED") m_eType = StrengthTypes::RANGED;
    else if (type == "BOMBARD") m_eType = StrengthTypes::BOMBARD;
    else if (type == "ANTIAIR") m_eType = StrengthTypes::ANTIAIR;
    else m_eType = StrengthTypes::MELEE;
    return true;
}

} // namespace GameEffects::Effects
