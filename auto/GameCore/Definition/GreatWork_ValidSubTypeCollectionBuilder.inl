#pragma once
#include "GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"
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
