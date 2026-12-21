#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb1e0
GameCore::Definition::Government_SlotCount * Government_SlotCountCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236570
    auto* row = new Government_SlotCount();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernmentSlotType(query->GetText(1));
    row->SetGovernmentType(query->GetText(2));
    row->SetNumSlots(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21fb2a0
const char * Government_SlotCountCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Government_SlotCounts";
}

// Linux XP2 RVA 0x21fb2b0
const char * Government_SlotCountCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentSlotType, GovernmentType, NumSlots FROM Government_SlotCounts ORDER BY rowid";
}

} // namespace GameCore::Definition
