#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitPerLuxuryAttackModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitPerLuxuryAttackModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359f70
const char * AdjustUnitPerLuxuryAttackModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_LUXURY_ATTACK_MODIFIER"; }

// Linux XP2 RVA 0x2359f80
void AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359f90
bool AdjustUnitPerLuxuryAttackModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235a010
bool AdjustUnitPerLuxuryAttackModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePerLuxuryAttackModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235a030
bool AdjustUnitPerLuxuryAttackModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePerLuxuryAttackModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPerLuxuryAttackModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>> autoregAdjustUnitPerLuxuryAttackModifier;
}
