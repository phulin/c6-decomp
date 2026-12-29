#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
namespace GameCore::Definition {
inline const char * StartingBoostedCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBoostedCivics";
}
}
namespace GameCore::Definition {
inline const char * StartingBoostedCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, Era FROM StartingBoostedCivics ORDER BY rowid";
}
}
