#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
namespace GameCore::Definition {
inline const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWork_ValidSubTypes";
}
}
namespace GameCore::Definition {
inline const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkObjectType, GreatWorkSlotType FROM GreatWork_ValidSubTypes ORDER BY rowid";
}
}
