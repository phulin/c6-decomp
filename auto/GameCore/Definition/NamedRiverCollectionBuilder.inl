#pragma once
#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedRiverCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRivers";
}
}
namespace GameCore::Definition {
inline const char * NamedRiverCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedRiverType FROM NamedRivers ORDER BY rowid";
}
}
