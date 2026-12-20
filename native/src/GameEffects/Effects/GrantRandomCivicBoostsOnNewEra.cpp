#include "GameEffects/Effects/GrantRandomCivicBoostsOnNewEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236cb10
const char * GrantRandomCivicBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236cb20
void GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
