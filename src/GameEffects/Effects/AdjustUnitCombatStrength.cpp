#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitCombatStrength.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitCombatStrength.cpp.h"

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
    switch (m_eType) {
    case StrengthTypes::MELEE:
        object->EditCombatModifiers().ChangeCombatStrengthModifier(m_iAmount);
        break;
    case StrengthTypes::RANGED:
        object->EditCombatModifiers().ChangeRangedStrengthModifier(m_iAmount);
        break;
    case StrengthTypes::BOMBARD:
        object->EditCombatModifiers().ChangeBombardStrengthModifier(m_iAmount);
        break;
    case StrengthTypes::ANTIAIR:
        object->EditCombatModifiers().ChangeAntiAirStrengthModifier(m_iAmount);
        break;
    }
    return true;
}

// Linux XP2 RVA 0x2356120
bool AdjustUnitCombatStrength::Remove(GameEffects::UnitReference object) {
    switch (m_eType) {
    case StrengthTypes::MELEE:
        object->EditCombatModifiers().ChangeCombatStrengthModifier(static_cast<int>(0u - m_iAmount));
        break;
    case StrengthTypes::RANGED:
        object->EditCombatModifiers().ChangeRangedStrengthModifier(static_cast<int>(0u - m_iAmount));
        break;
    case StrengthTypes::BOMBARD:
        object->EditCombatModifiers().ChangeBombardStrengthModifier(static_cast<int>(0u - m_iAmount));
        break;
    case StrengthTypes::ANTIAIR:
        object->EditCombatModifiers().ChangeAntiAirStrengthModifier(static_cast<int>(0u - m_iAmount));
        break;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitCombatStrength.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>> autoregAdjustUnitCombatStrength;
}
