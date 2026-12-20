#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef740
GameCore::Definition::CivicRandomCost * CivicRandomCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<CivicRandomCost>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetCost(query->GetInt(2));
    return row.release();
}

// Linux XP2 RVA 0x21ef7e0
const char * CivicRandomCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicRandomCosts";
}

// Linux XP2 RVA 0x21ef7f0
const char * CivicRandomCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, Cost FROM CivicRandomCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
