#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameEffects/Effects/AdjustUnitFlankingBonusModifier.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitFlankingBonusModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>> autoregAdjustUnitFlankingBonusModifier;
}
