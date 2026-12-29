#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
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
