#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"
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
