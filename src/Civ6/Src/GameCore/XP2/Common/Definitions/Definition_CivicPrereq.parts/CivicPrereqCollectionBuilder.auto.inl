#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
namespace GameCore::Definition {
inline const char * CivicPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicPrereqs";
}
}
namespace GameCore::Definition {
inline const char * CivicPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, PrereqCivic FROM CivicPrereqs ORDER BY rowid";
}
}
