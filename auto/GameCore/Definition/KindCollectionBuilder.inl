#pragma once
#include "GameCore/Definition/KindCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * KindCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Kinds";
}
}
namespace GameCore::Definition {
inline const char * KindCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind FROM Kinds ORDER BY rowid";
}
}
