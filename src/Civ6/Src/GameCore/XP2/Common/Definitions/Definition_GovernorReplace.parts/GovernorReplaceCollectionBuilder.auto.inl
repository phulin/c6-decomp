#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
namespace GameCore::Definition {
inline const char * GovernorReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorReplaces";
}
}
namespace GameCore::Definition {
inline const char * GovernorReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ReplacesGovernorType, UniqueGovernorType FROM GovernorReplaces ORDER BY rowid";
}
}
