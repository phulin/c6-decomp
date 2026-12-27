#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitForceRetreat.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitForceRetreat.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357840
const char * AdjustUnitForceRetreat::GetTypeName() { return "EFFECT_ADJUST_UNIT_FORCE_RETREAT"; }

// Linux XP2 RVA 0x2357850
void AdjustUnitForceRetreat::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357860
bool AdjustUnitForceRetreat::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bForceRetreat = args.GetBooleanValue("ForceRetreat", false);
    return true;
}

// Linux XP2 RVA 0x23578c0
bool AdjustUnitForceRetreat::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetForceRetreat(m_bForceRetreat);
    return true;
}

// Linux XP2 RVA 0x23578e0
bool AdjustUnitForceRetreat::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetForceRetreat(!m_bForceRetreat);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitForceRetreat.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>> autoregAdjustUnitForceRetreat;
}
