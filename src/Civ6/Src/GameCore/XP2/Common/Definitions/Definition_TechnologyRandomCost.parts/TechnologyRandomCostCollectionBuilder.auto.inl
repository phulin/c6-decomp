#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
namespace GameCore::Definition {
inline const char * TechnologyRandomCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TechnologyRandomCosts";
}
}
namespace GameCore::Definition {
inline const char * TechnologyRandomCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Cost, TechnologyType FROM TechnologyRandomCosts ORDER BY rowid";
}
}
