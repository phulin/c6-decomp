#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
namespace GameCore::Definition {
inline const char * StartingCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingCivics";
}
}
namespace GameCore::Definition {
inline const char * StartingCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, Era FROM StartingCivics ORDER BY rowid";
}
}
