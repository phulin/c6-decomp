#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitMilitaryPoliciesCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitMilitaryPoliciesCombatModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23597f0
const char * AdjustUnitMilitaryPoliciesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_POLICIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359800
void AdjustUnitMilitaryPoliciesCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359810
bool AdjustUnitMilitaryPoliciesCombatModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2359890
bool AdjustUnitMilitaryPoliciesCombatModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberMilitaryPoliciesCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23598b0
bool AdjustUnitMilitaryPoliciesCombatModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberMilitaryPoliciesCombatModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitMilitaryPoliciesCombatModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>> autoregAdjustUnitMilitaryPoliciesCombatModifier;
}
