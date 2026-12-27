#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitBarbarianCombat.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitBarbarianCombat.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23555b0
const char * AdjustUnitBarbarianCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT"; }

// Linux XP2 RVA 0x23555c0
void AdjustUnitBarbarianCombat::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23555d0
bool AdjustUnitBarbarianCombat::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2355650
bool AdjustUnitBarbarianCombat::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeVersusBarbarian(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2355670
bool AdjustUnitBarbarianCombat::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeVersusBarbarian(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitBarbarianCombat.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>> autoregAdjustUnitBarbarianCombat;
}
