#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEnableWallAttack.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitEnableWallAttack.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356e00
const char * AdjustUnitEnableWallAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK"; }

// Linux XP2 RVA 0x2356e10
void AdjustUnitEnableWallAttack::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2356e20
bool AdjustUnitEnableWallAttack::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2356ec0
bool AdjustUnitEnableWallAttack::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetEnableWallAttack(!m_Enable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>> autoregAdjustUnitEnableWallAttack;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356e90
bool AdjustUnitEnableWallAttack::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetEnableWallAttack(m_Enable != 0);
    return true;
}

} // namespace GameEffects::Effects
