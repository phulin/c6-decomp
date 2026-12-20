#include "GameEffects/Effects/GrantAllTechnologyBoostByEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2369bc0
bool GameEffects::Effects::GrantAllTechnologyBoostByEra::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369ac0
const char * GrantAllTechnologyBoostByEra::GetTypeName() { return "EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x2369ad0
void GrantAllTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
