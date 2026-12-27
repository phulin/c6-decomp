#pragma once
#include "GameCore/Definition/UnitReplaceCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * UnitReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitReplaces";
}
}
namespace GameCore::Definition {
inline const char * UnitReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueUnitType, ReplacesUnitType FROM UnitReplaces ORDER BY rowid";
}
}
