#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef7e0
const char* CivicRandomCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicRandomCosts";
}

// Linux XP2 RVA 0x21ef7f0
const char* CivicRandomCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, Cost FROM CivicRandomCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
