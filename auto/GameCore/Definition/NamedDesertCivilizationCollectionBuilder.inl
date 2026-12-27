#pragma once
#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedDesertCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDesertCivilizations";
}
}
namespace GameCore::Definition {
inline const char * NamedDesertCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedDesertType FROM NamedDesertCivilizations ORDER BY rowid";
}
}
