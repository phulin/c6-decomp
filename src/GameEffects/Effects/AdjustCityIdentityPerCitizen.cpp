#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityIdentityPerCitizen.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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
