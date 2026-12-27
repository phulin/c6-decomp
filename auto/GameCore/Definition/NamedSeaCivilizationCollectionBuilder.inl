#pragma once
#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedSeaCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedSeaCivilizations";
}
}
namespace GameCore::Definition {
inline const char * NamedSeaCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedSeaType FROM NamedSeaCivilizations ORDER BY rowid";
}
}
