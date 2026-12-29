#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustLoyaltyFromGreatWorksCitizenModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>> autoregAdjustLoyaltyFromGreatWorksCitizenModifier;
}
