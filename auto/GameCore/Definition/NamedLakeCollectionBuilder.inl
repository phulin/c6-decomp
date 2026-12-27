#pragma once
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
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
