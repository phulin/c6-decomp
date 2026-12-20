#include "GameEffects/Effects/GrantYieldPerFeatureTypeInCity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236f2d0
bool GameEffects::Effects::GrantYieldPerFeatureTypeInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f080
const char * GrantYieldPerFeatureTypeInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_FEATURE_IN_CITY"; }

// Linux XP2 RVA 0x236f090
void GrantYieldPerFeatureTypeInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
