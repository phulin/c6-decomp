#include "GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdc80
GameCore::Definition::GreatWorkSlotType * GreatWorkSlotTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239280
    auto* row = new GreatWorkSlotType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkSlotType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21fdd00
const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorkSlotTypes";
}

// Linux XP2 RVA 0x21fdd10
const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkSlotType FROM GreatWorkSlotTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
