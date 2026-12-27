#pragma once
#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedRiverCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRiverCivilizations";
}
}
namespace GameCore::Definition {
inline const char * NamedRiverCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedRiverType FROM NamedRiverCivilizations ORDER BY rowid";
}
}
