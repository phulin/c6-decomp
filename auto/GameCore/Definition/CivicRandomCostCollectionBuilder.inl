#pragma once
#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"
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
