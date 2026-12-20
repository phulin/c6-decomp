#include "GameEffects/Effects/GrantRandomTechnologyBoostsOnNewEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ce10
const char * GrantRandomTechnologyBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236ce20
void GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
