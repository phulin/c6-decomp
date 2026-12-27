#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameEffects/Effects/AdjustUnitSupportBonusModifier.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitSupportBonusModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>> autoregAdjustUnitSupportBonusModifier;
}
