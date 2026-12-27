#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitNeighborCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitNeighborCombatModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359b50
const char * AdjustUnitNeighborCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_NEIGHBOR_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359b60
void AdjustUnitNeighborCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359b70
bool AdjustUnitNeighborCombatModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2359bf0
bool AdjustUnitNeighborCombatModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberNeighborCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2359c10
bool AdjustUnitNeighborCombatModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberNeighborCombatModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitNeighborCombatModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>> autoregAdjustUnitNeighborCombatModifier;
}
