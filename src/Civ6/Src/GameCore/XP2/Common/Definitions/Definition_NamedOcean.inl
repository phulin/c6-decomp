#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
namespace GameCore::Definition {
inline const char * NamedOceanCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedOceans";
}
}
namespace GameCore::Definition {
inline const char * NamedOceanCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedOceanType FROM NamedOceans ORDER BY rowid";
}
}
