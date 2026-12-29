#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitAgainstDistrictCombatBonus.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitAgainstDistrictCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d76d0
const char * AdjustUnitAgainstDistrictCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_AGAINST_DISTRICT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d76e0
void AdjustUnitAgainstDistrictCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d76f0
bool AdjustUnitAgainstDistrictCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d7770
bool AdjustUnitAgainstDistrictCombatBonus::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeCombatBonusAgainstDistrict(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d7790
bool AdjustUnitAgainstDistrictCombatBonus::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeCombatBonusAgainstDistrict(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>> autoregAdjustUnitAgainstDistrictCombatBonus;
}
