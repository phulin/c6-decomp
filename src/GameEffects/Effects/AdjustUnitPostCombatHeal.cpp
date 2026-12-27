#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitPostCombatHeal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitPostCombatHeal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a130
const char * AdjustUnitPostCombatHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_COMBAT_HEAL"; }

// Linux XP2 RVA 0x235a140
void AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a150
bool AdjustUnitPostCombatHeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iHealAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235a1d0
bool AdjustUnitPostCombatHeal::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePostCombatHeal(m_iHealAmount);
    return true;
}

// Linux XP2 RVA 0x235a1f0
bool AdjustUnitPostCombatHeal::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePostCombatHeal(static_cast<int>(0u - m_iHealAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPostCombatHeal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>> autoregAdjustUnitPostCombatHeal;
}
