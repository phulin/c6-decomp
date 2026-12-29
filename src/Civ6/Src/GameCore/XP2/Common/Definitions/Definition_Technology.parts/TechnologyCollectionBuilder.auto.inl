#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * TechnologyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Technologies";
}
}
namespace GameCore::Definition {
inline const char * TechnologyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, BarbarianFree, Cost, Critical, Description, EmbarkAll, EmbarkUnitType, "
           "EraType, Name, Repeatable, TechnologyType, UITreeRow FROM Technologies ORDER BY rowid";
}
}
