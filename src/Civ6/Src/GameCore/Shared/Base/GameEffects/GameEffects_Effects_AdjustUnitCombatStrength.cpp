#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitCombatStrength.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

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

// Linux XP2 RVA 0x23560a0
bool AdjustUnitCombatStrength::Apply(GameEffects::UnitReference object) {
    if (m_eType == StrengthTypes::MELEE)
        object->EditCombatModifiers().ChangeCombatStrengthModifier(m_iAmount);
    else if (m_eType == StrengthTypes::RANGED)
        object->EditCombatModifiers().ChangeRangedStrengthModifier(m_iAmount);
    else if (m_eType == StrengthTypes::BOMBARD)
        object->EditCombatModifiers().ChangeBombardStrengthModifier(m_iAmount);
    else if (m_eType == StrengthTypes::ANTIAIR)
        object->EditCombatModifiers().ChangeAntiAirStrengthModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2356120
bool AdjustUnitCombatStrength::Remove(GameEffects::UnitReference object) {
    if (m_eType == StrengthTypes::MELEE)
        object->EditCombatModifiers().ChangeCombatStrengthModifier(-m_iAmount);
    else if (m_eType == StrengthTypes::RANGED)
        object->EditCombatModifiers().ChangeRangedStrengthModifier(-m_iAmount);
    else if (m_eType == StrengthTypes::BOMBARD)
        object->EditCombatModifiers().ChangeBombardStrengthModifier(-m_iAmount);
    else if (m_eType == StrengthTypes::ANTIAIR)
        object->EditCombatModifiers().ChangeAntiAirStrengthModifier(-m_iAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>> autoregAdjustUnitCombatStrength;
}
