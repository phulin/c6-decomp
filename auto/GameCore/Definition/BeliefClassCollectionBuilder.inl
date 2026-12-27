#pragma once
#include "GameCore/Definition/BeliefClassCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * BeliefClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BeliefClasses";
}
}
namespace GameCore::Definition {
inline const char * BeliefClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdoptionOrder, BeliefClassType, MaxInReligion, Name FROM BeliefClasses ORDER BY rowid";
}
}
