#include "GameEffects/Effects/GrantRandomCivicBoostByEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236cb00
bool GameEffects::Effects::GrantRandomCivicBoostByEra::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c920
const char * GrantRandomCivicBoostByEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x236c930
void GrantRandomCivicBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("StartEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.Argument("EndEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
}

} // namespace GameEffects::Effects
