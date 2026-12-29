#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
namespace GameCore::Definition {
inline const char * CivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics";
}
}
namespace GameCore::Definition {
inline const char * CivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, CivicType, Cost, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, UITreeRow FROM Civics ORDER BY rowid";
}
}
