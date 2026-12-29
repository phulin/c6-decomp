#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.h"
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
