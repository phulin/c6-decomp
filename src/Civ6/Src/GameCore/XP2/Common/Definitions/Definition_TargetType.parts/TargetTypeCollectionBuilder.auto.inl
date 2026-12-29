#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
namespace GameCore::Definition {
inline const char * TargetTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TargetTypes";
}
}
namespace GameCore::Definition {
inline const char * TargetTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TargetType FROM TargetTypes ORDER BY rowid";
}
}
