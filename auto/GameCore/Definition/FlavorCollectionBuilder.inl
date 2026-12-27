#pragma once
#include "GameCore/Definition/FlavorCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * FlavorCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Flavors";
}
}
namespace GameCore::Definition {
inline const char * FlavorCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FlavorType FROM Flavors ORDER BY rowid";
}
}
