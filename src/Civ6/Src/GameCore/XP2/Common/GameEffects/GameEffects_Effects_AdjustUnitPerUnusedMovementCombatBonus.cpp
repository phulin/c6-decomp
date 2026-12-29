#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitPerUnusedMovementCombatBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitPerUnusedMovementCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8300
const char * AdjustUnitPerUnusedMovementCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_UNUSED_MOVEMENT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d8310
void AdjustUnitPerUnusedMovementCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8320
bool AdjustUnitPerUnusedMovementCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d83a0
bool AdjustUnitPerUnusedMovementCombatBonus::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePerUnusedMovementCombatModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d83c0
bool AdjustUnitPerUnusedMovementCombatBonus::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePerUnusedMovementCombatModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>> autoregAdjustUnitPerUnusedMovementCombatBonus;
}
