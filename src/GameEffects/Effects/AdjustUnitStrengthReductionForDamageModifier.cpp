#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthReductionForDamageModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitStrengthReductionForDamageModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b770
const char * AdjustUnitStrengthReductionForDamageModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER"; }

// Linux XP2 RVA 0x235b780
void AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b790
bool AdjustUnitStrengthReductionForDamageModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235b810
bool AdjustUnitStrengthReductionForDamageModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeStrengthReductionForDamageModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x235b830
bool AdjustUnitStrengthReductionForDamageModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeStrengthReductionForDamageModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitStrengthReductionForDamageModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>> autoregAdjustUnitStrengthReductionForDamageModifier;
}
