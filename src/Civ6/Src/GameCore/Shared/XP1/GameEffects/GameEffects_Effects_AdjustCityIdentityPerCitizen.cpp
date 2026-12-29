#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityIdentityPerCitizen.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityIdentityPerCitizen.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2ff0
const char * AdjustCityIdentityPerCitizen::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_CITIZEN"; }

// Linux XP2 RVA 0x23a3000
void AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3010
bool AdjustCityIdentityPerCitizen::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    return true;
}

// Linux XP2 RVA 0x23a30a0
bool AdjustCityIdentityPerCitizen::Apply(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeExtraIdentityPerTurnPerCitizen(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a30e0
bool AdjustCityIdentityPerCitizen::Remove(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeExtraIdentityPerTurnPerCitizen(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>> autoregAdjustCityIdentityPerCitizen;
}
