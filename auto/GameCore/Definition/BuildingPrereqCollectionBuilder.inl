#pragma once
#include "GameCore/Definition/BuildingPrereqCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BuildingPrereqs";
}
}
namespace GameCore::Definition {
inline const char * BuildingPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, PrereqBuilding FROM BuildingPrereqs ORDER BY rowid";
}
}
