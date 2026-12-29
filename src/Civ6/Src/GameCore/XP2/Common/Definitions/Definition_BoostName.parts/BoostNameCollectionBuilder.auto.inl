#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
namespace GameCore::Definition {
inline const char * BoostNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BoostNames";
}
}
namespace GameCore::Definition {
inline const char * BoostNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BoostType, BoostValue FROM BoostNames ORDER BY rowid";
}
}
