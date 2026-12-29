#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
namespace GameCore::Definition {
inline const char * StartingGovernmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingGovernments";
}
}
namespace GameCore::Definition {
inline const char * StartingGovernmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Change, Era, Government FROM StartingGovernments ORDER BY rowid";
}
}
