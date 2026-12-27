#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitCannotAttack.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitCannotAttack.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355b10
const char * AdjustUnitCannotAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_CANNOT_ATTACK"; }

// Linux XP2 RVA 0x2355b20
void AdjustUnitCannotAttack::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355b30
bool AdjustUnitCannotAttack::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Disable = args.GetBooleanValue("Disable", false);
    return true;
}

// Linux XP2 RVA 0x2355b90
bool AdjustUnitCannotAttack::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetCannotAttack(m_Disable);
    return true;
}

// Linux XP2 RVA 0x2355bb0
bool AdjustUnitCannotAttack::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetCannotAttack(!m_Disable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitCannotAttack.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>> autoregAdjustUnitCannotAttack;
}
