#pragma once
#include "GameCore/Definition/NamedOceanCivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedOceanCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedOceanCivilizations";
}
}
namespace GameCore::Definition {
inline const char * NamedOceanCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedOceanType FROM NamedOceanCivilizations ORDER BY rowid";
}
}
