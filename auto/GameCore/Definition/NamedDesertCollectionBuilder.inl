#pragma once
#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedDesertCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDeserts";
}
}
namespace GameCore::Definition {
inline const char * NamedDesertCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedDesertType FROM NamedDeserts ORDER BY rowid";
}
}
