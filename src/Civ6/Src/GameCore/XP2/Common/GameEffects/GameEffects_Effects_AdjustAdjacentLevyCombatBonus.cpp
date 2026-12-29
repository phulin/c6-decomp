#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAdjacentLevyCombatBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustAdjacentLevyCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd050
const char * AdjustAdjacentLevyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_LEVIED_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23cd060
void AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cd070
bool AdjustAdjacentLevyCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cd0f0
bool AdjustAdjacentLevyCombatBonus::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAdjacentLevyCombatModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cd110
bool AdjustAdjacentLevyCombatBonus::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAdjacentLevyCombatModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>> autoregAdjustAdjacentLevyCombatBonus;
}
