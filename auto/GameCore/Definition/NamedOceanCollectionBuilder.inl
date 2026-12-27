#pragma once
#include "GameCore/Definition/NamedOceanCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedOceanCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedOceans";
}
}
namespace GameCore::Definition {
inline const char * NamedOceanCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedOceanType FROM NamedOceans ORDER BY rowid";
}
}
