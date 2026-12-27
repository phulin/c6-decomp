#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustUnitPillageImprovementModifier.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitPillageImprovementModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9800
const char * AdjustUnitPillageImprovementModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a9810
void AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9820
bool AdjustUnitPillageImprovementModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    if (m_Amount < 10) m_Amount = static_cast<int>(100u * m_Amount - 100u);
    return true;
}

// Linux XP2 RVA 0x23a98b0
bool AdjustUnitPillageImprovementModifier::Apply(GameEffects::PlayerReference object) {
    object->ChangePillageImprovementModifiers(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a98d0
bool AdjustUnitPillageImprovementModifier::Remove(GameEffects::PlayerReference object) {
    object->ChangePillageImprovementModifiers(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPillageImprovementModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>> autoregAdjustUnitPillageImprovementModifier;
}
