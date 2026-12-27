#pragma once
#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_YieldsOutsideTerritories";
}
}
namespace GameCore::Definition {
inline const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType FROM Improvement_YieldsOutsideTerritories ORDER BY rowid";
}
}
