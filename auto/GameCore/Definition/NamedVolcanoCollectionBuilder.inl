#pragma once
#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedVolcanoCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedVolcanoes";
}
}
namespace GameCore::Definition {
inline const char * NamedVolcanoCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedVolcanoType FROM NamedVolcanoes ORDER BY rowid";
}
}
