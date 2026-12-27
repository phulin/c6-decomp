#pragma once
#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedMountainCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountainCivilizations";
}
}
namespace GameCore::Definition {
inline const char * NamedMountainCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedMountainType FROM NamedMountainCivilizations ORDER BY rowid";
}
}
