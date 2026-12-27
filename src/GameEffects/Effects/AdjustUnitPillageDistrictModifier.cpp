#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustUnitPillageDistrictModifier.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitPillageDistrictModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a96c0
const char * AdjustUnitPillageDistrictModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER"; }

// Linux XP2 RVA 0x23a96d0
void AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a96e0
bool AdjustUnitPillageDistrictModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    if (m_Amount < 10) m_Amount = static_cast<int>(100u * m_Amount - 100u);
    return true;
}

// Linux XP2 RVA 0x23a97c0
bool AdjustUnitPillageDistrictModifier::Apply(GameEffects::PlayerReference object) {
    object->ChangePillageDistrictModifiers(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a97e0
bool AdjustUnitPillageDistrictModifier::Remove(GameEffects::PlayerReference object) {
    object->ChangePillageDistrictModifiers(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPillageDistrictModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>> autoregAdjustUnitPillageDistrictModifier;
}
