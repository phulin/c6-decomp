#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369bd0
const char * GrantCityOwnerInfluenceTokenWonder::GetTypeName() { return "EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER"; }

// Linux XP2 RVA 0x2369be0
void GrantCityOwnerInfluenceTokenWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
