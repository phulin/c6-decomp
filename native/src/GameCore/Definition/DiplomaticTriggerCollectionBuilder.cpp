#include "GameCore/Definition/DiplomaticTriggerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3c40
GameCore::Definition::DiplomaticTrigger * DiplomaticTriggerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<DiplomaticTrigger>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTriggerType(query->GetText(1));
    return row.release();
}

// Linux XP2 RVA 0x21f3cc0
const char * DiplomaticTriggerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggers";
}

// Linux XP2 RVA 0x21f3cd0
const char * DiplomaticTriggerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TriggerType FROM DiplomaticTriggers ORDER BY rowid";
}

} // namespace GameCore::Definition
