#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
namespace GameCore::Definition {
inline const char * ContinentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Continents";
}
}
namespace GameCore::Definition {
inline const char * ContinentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ContinentType, Description FROM Continents ORDER BY rowid";
}
}
