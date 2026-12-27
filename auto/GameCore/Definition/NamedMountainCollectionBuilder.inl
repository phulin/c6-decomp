#pragma once
#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedMountainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountains";
}
}
namespace GameCore::Definition {
inline const char * NamedMountainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedMountainType FROM NamedMountains ORDER BY rowid";
}
}
