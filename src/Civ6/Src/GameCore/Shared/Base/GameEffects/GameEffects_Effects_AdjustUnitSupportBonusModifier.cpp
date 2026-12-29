#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSupportBonusModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitSupportBonusModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b850
const char * AdjustUnitSupportBonusModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_SUPPORT_BONUS_MODIFIER"; }

// Linux XP2 RVA 0x235b860
void AdjustUnitSupportBonusModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b870
bool AdjustUnitSupportBonusModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235b8f0
bool AdjustUnitSupportBonusModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeSupportBonusModifier(m_Percent);
    return true;
}

// Linux XP2 RVA 0x235b910
bool AdjustUnitSupportBonusModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeSupportBonusModifier(m_Percent == 0);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>> autoregAdjustUnitSupportBonusModifier;
}
