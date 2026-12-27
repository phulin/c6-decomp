#include "FixedPointT.inl"
#include "GameCore/City/Culture.hpp"
#include "GameEffects/Effects/AdjustLoyaltyFromGreatWorksCitizenModifier.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustLoyaltyFromGreatWorksCitizenModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1ce0
const char * AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() { return "EFFECT_ADJUST_LOYALTY_FROM_GREAT_WORKS_CITIZENS"; }

// Linux XP2 RVA 0x23d1cf0
void AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d1d00
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d1d80
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeLoyaltyFromGreatWorksCitizen(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d1da0
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeLoyaltyFromGreatWorksCitizen(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustLoyaltyFromGreatWorksCitizenModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>> autoregAdjustLoyaltyFromGreatWorksCitizenModifier;
}
