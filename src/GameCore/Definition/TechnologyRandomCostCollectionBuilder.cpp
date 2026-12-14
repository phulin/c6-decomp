#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219aa0
const char* TechnologyRandomCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TechnologyRandomCosts";
}

// Linux XP2 RVA 0x2219ab0
const char* TechnologyRandomCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Cost, TechnologyType FROM TechnologyRandomCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
