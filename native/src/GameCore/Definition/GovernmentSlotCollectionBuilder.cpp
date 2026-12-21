#include "GameCore/Definition/GovernmentSlotCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21faf90
GameCore::Definition::GovernmentSlot * GovernmentSlotCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236350
    auto* row = new GovernmentSlot();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowsAnyPolicy(query->GetBool(1));
    row->SetGovernmentSlotType(query->GetText(2));
    row->SetName(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21fb050
const char * GovernmentSlotCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentSlots";
}

// Linux XP2 RVA 0x21fb060
const char * GovernmentSlotCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowsAnyPolicy, GovernmentSlotType, Name FROM GovernmentSlots ORDER BY rowid";
}

} // namespace GameCore::Definition
