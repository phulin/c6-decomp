#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
namespace GameCore::Definition {
inline const char * CityNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CityNames";
}
}
namespace GameCore::Definition {
inline const char * CityNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityName, CivilizationType, ContinentType, ID, LeaderType, SortIndex FROM CityNames "
           "ORDER BY rowid";
}
}
