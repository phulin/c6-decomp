#pragma once
#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedLakeCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedLakeCivilizations";
}
}
namespace GameCore::Definition {
inline const char * NamedLakeCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedLakeType FROM NamedLakeCivilizations ORDER BY rowid";
}
}
