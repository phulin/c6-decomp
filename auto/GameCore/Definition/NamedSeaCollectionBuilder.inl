#pragma once
#include "GameCore/Definition/NamedSeaCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedSeaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedSeas";
}
}
namespace GameCore::Definition {
inline const char * NamedSeaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedSeaType FROM NamedSeas ORDER BY rowid";
}
}
