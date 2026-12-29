#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
namespace GameCore::Definition {
inline const char * NamedLakeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedLakes";
}
}
namespace GameCore::Definition {
inline const char * NamedLakeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedLakeType FROM NamedLakes ORDER BY rowid";
}
}
