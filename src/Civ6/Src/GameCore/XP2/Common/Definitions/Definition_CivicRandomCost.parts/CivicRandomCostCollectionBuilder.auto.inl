#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"
namespace GameCore::Definition {
inline const char * CivicRandomCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicRandomCosts";
}
}
namespace GameCore::Definition {
inline const char * CivicRandomCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, Cost FROM CivicRandomCosts ORDER BY rowid";
}
}
