#pragma once
#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedVolcanoCivilizations";
}
}
namespace GameCore::Definition {
inline const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedVolcanoType FROM NamedVolcanoCivilizations ORDER BY rowid";
}
}
