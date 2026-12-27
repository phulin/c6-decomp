#pragma once
#include "GameCore/Definition/GovernorCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernorCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governors";
}
}
namespace GameCore::Definition {
inline const char * GovernorCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AssignCityState, Description, GovernorType, IdentityPressure, Image, Name, ShortTitle,"
           " Title, TraitType, TransitionStrength FROM Governors ORDER BY rowid";
}
}
