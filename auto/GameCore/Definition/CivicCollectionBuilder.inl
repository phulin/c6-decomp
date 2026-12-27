#pragma once
#include "GameCore/Definition/CivicCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics";
}
}
namespace GameCore::Definition {
inline const char * CivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, CivicType, Cost, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, UITreeRow FROM Civics ORDER BY rowid";
}
}
