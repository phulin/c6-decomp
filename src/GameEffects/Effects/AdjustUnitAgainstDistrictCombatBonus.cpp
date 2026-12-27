#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitAgainstDistrictCombatBonus.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitAgainstDistrictCombatBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>> autoregAdjustUnitAgainstDistrictCombatBonus;
}
