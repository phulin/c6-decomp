#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.h"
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
