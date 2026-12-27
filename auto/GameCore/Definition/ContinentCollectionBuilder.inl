#pragma once
#include "GameCore/Definition/ContinentCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ContinentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Continents";
}
}
namespace GameCore::Definition {
inline const char * ContinentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ContinentType, Description FROM Continents ORDER BY rowid";
}
}
