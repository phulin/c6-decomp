#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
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
