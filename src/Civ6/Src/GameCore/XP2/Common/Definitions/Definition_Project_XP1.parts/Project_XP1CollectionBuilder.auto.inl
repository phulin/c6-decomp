#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP1.h"
namespace GameCore::Definition {
inline const char * Project_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_XP1";
}
}
namespace GameCore::Definition {
inline const char * Project_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, IdentityPerCitizenChange, ProjectType, UnlocksFromEffect FROM Projects_XP1 ORDER BY "
           "rowid";
}
}
