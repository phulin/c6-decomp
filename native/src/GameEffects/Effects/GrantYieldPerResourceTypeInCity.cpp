#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236f680
bool GameEffects::Effects::GrantYieldPerResourceTypeInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f4c0
const char * GrantYieldPerResourceTypeInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_RESOURCE_IN_CITY"; }

// Linux XP2 RVA 0x236f4d0
void GrantYieldPerResourceTypeInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236f670
bool GrantYieldPerResourceTypeInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects
