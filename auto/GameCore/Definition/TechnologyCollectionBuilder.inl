#pragma once
#include "GameCore/Definition/TechnologyCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * TechnologyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Technologies";
}
}
namespace GameCore::Definition {
inline const char * TechnologyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, Cost, Critical, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, TechnologyType, UITreeRow FROM Technologies ORDER BY rowid";
}
}
