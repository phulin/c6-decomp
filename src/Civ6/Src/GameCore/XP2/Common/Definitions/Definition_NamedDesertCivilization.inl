#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"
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
