#pragma once
#include "GameCore/Definition/WarCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * WarCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Wars";
}
}
namespace GameCore::Definition {
inline const char * WarCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Name, WarType FROM Wars ORDER BY rowid";
}
}
