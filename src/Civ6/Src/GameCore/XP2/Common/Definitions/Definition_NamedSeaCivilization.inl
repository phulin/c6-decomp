#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"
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
