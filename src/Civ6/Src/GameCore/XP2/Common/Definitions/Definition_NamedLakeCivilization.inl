#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.h"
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
