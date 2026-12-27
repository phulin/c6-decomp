#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustAdjacentLevyCombatBonus.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAdjacentLevyCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd050
const char * AdjustAdjacentLevyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_LEVIED_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23cd060
void AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cd070
bool AdjustAdjacentLevyCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cd0f0
bool AdjustAdjacentLevyCombatBonus::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAdjacentLevyCombatModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cd110
bool AdjustAdjacentLevyCombatBonus::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAdjacentLevyCombatModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAdjacentLevyCombatBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>> autoregAdjustAdjacentLevyCombatBonus;
}
