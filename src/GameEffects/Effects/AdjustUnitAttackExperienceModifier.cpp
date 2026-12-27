#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitAttackExperienceModifier.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitAttackExperienceModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23553f0
const char * AdjustUnitAttackExperienceModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_EXPERIENCE_MODIFIER"; }

// Linux XP2 RVA 0x2355400
void AdjustUnitAttackExperienceModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355410
bool AdjustUnitAttackExperienceModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2355490
bool AdjustUnitAttackExperienceModifier::Apply(GameEffects::UnitReference object) {
    object->EditExperience().ChangeAttackingExperienceModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23554b0
bool AdjustUnitAttackExperienceModifier::Remove(GameEffects::UnitReference object) {
    object->EditExperience().ChangeAttackingExperienceModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitAttackExperienceModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>> autoregAdjustUnitAttackExperienceModifier;
}
