#include "GameCore/Definition/GovernorCollectionBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Player/Governors.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb700
const char * GovernorCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governors";
}

// Linux XP2 RVA 0x21fb710
const char * GovernorCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AssignCityState, Description, GovernorType, IdentityPressure, Image, Name, ShortTitle,"
           " Title, TraitType, TransitionStrength FROM Governors ORDER BY rowid";
}

} // namespace GameCore::Definition
