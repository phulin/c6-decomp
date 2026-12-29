#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
namespace GameCore::Definition {
inline const char * NamedMountainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountains";
}
}
namespace GameCore::Definition {
inline const char * NamedMountainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedMountainType FROM NamedMountains ORDER BY rowid";
}
}
