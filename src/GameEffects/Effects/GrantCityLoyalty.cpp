#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantCityLoyalty.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantCityLoyalty.cpp.h"

// Linux XP2 RVA 0x23ae1e0
bool GameEffects::Effects::GrantCityLoyalty::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ae0e0
const char * GrantCityLoyalty::GetTypeName() { return "EFFECT_GRANT_CITY_LOYALTY"; }

// Linux XP2 RVA 0x23ae0f0
void GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ae1d0
bool GrantCityLoyalty::Remove(GameEffects::CityReference object) { return false; }

// Linux XP2 RVA 0x23ae100
bool GrantCityLoyalty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    return true;
}

} // namespace GameEffects::Effects
