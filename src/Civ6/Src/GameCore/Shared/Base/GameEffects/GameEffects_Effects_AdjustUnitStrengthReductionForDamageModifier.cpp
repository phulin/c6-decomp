#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitStrengthReductionForDamageModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitStrengthReductionForDamageModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b770
const char * AdjustUnitStrengthReductionForDamageModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER"; }

// Linux XP2 RVA 0x235b780
void AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b790
bool AdjustUnitStrengthReductionForDamageModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235b810
bool AdjustUnitStrengthReductionForDamageModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeStrengthReductionForDamageModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x235b830
bool AdjustUnitStrengthReductionForDamageModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeStrengthReductionForDamageModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>> autoregAdjustUnitStrengthReductionForDamageModifier;
}
