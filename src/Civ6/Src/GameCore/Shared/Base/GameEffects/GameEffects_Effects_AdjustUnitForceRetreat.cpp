#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitForceRetreat.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>> autoregAdjustUnitForceRetreat;
}
