#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustNumberAlliesCombatBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>> autoregAdjustNumberAlliesCombatBonus;
}
