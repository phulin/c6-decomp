#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustNumberAlliesCombatBonus.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustNumberAlliesCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2360
const char * AdjustNumberAlliesCombatBonus::GetTypeName() { return "EFFECT_ADJUST_NUMBER_ALLIES_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d2370
void AdjustNumberAlliesCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d2380
bool AdjustNumberAlliesCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d2400
bool AdjustNumberAlliesCombatBonus::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberAlliesCombatModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d2420
bool AdjustNumberAlliesCombatBonus::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeNumberAlliesCombatModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustNumberAlliesCombatBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>> autoregAdjustNumberAlliesCombatBonus;
}
