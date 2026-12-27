#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitNumAttacks.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitNumAttacks.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359de0
const char * AdjustUnitNumAttacks::GetTypeName() { return "EFFECT_ADJUST_UNIT_NUM_ATTACKS"; }

// Linux XP2 RVA 0x2359df0
void AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359e00
bool AdjustUnitNumAttacks::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iNumAttacks = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2359e80
bool AdjustUnitNumAttacks::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeBonusAttacks(m_iNumAttacks);
    return true;
}

// Linux XP2 RVA 0x2359ea0
bool AdjustUnitNumAttacks::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeBonusAttacks(static_cast<int>(0u - m_iNumAttacks));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitNumAttacks.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>> autoregAdjustUnitNumAttacks;
}
