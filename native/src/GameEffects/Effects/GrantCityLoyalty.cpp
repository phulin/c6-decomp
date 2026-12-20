#include "GameEffects/Effects/GrantCityLoyalty.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23ae1e0
bool GameEffects::Effects::GrantCityLoyalty::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ae0e0
const char * GrantCityLoyalty::GetTypeName() { return "EFFECT_GRANT_CITY_LOYALTY"; }

// Linux XP2 RVA 0x23ae0f0
void GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
