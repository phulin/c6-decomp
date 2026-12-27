#pragma once
#include "GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_BuildingPrereqs";
}
}
namespace GameCore::Definition {
inline const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, NumSupported, PrereqBuilding, Unit FROM Unit_BuildingPrereqs ORDER BY rowid";
}
}
