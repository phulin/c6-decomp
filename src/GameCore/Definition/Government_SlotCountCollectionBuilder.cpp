#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/government_slot_count.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb1e0
Government_SlotCount* Government_SlotCountCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Government_SlotCount>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernmentSlotType(query->GetText(1));
    row->SetGovernmentType(query->GetText(2));
    row->SetNumSlots(query->GetInt(3));
    return row.release();
}

// Linux XP2 RVA 0x21fb2a0
const char* Government_SlotCountCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Government_SlotCounts";
}

// Linux XP2 RVA 0x21fb2b0
const char* Government_SlotCountCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentSlotType, GovernmentType, NumSlots FROM Government_SlotCounts ORDER BY rowid";
}

} // namespace GameCore::Definition
