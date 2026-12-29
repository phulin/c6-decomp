#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitFlankingBonusModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitFlankingBonusModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357750
const char * AdjustUnitFlankingBonusModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_FLANKING_BONUS_MODIFIER"; }

// Linux XP2 RVA 0x2357760
void AdjustUnitFlankingBonusModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357770
bool AdjustUnitFlankingBonusModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23577f0
bool AdjustUnitFlankingBonusModifier::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeFlankingBonusModifier(m_Percent);
    return true;
}

// Linux XP2 RVA 0x2357810
bool AdjustUnitFlankingBonusModifier::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeFlankingBonusModifier(m_Percent == 0);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>> autoregAdjustUnitFlankingBonusModifier;
}
