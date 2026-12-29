#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.h"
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
