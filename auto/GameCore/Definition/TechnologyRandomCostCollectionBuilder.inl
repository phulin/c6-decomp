#pragma once
#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"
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
