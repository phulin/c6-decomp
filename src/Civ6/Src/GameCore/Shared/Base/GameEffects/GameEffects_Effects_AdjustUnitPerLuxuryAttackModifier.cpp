#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitPerLuxuryAttackModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitPerLuxuryAttackModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359f70
const char * AdjustUnitPerLuxuryAttackModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_LUXURY_ATTACK_MODIFIER"; }

// Linux XP2 RVA 0x2359f80
void AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359f90
bool AdjustUnitPerLuxuryAttackModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235a010
bool AdjustUnitPerLuxuryAttackModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePerLuxuryAttackModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235a030
bool AdjustUnitPerLuxuryAttackModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePerLuxuryAttackModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>> autoregAdjustUnitPerLuxuryAttackModifier;
}
