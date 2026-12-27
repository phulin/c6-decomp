#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitNoReductionForDamage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitNoReductionForDamage.cpp.h"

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

// Linux XP2 RVA 0x2359d90
bool AdjustUnitNoReductionForDamage::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetNoReductionForDamage(m_bNoReduction);
    return true;
}

// Linux XP2 RVA 0x2359db0
bool AdjustUnitNoReductionForDamage::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetNoReductionForDamage(!m_bNoReduction);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitNoReductionForDamage.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>> autoregAdjustUnitNoReductionForDamage;
}
