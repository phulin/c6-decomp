#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitHolyCitiesCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitHolyCitiesCombatModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358770
const char * AdjustUnitHolyCitiesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_HOLY_CITIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2358780
void AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358790
bool AdjustUnitHolyCitiesCombatModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2358810
bool AdjustUnitHolyCitiesCombatModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberHolyCitiesCombatModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2358830
bool AdjustUnitHolyCitiesCombatModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberHolyCitiesCombatModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitHolyCitiesCombatModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>> autoregAdjustUnitHolyCitiesCombatModifier;
}
