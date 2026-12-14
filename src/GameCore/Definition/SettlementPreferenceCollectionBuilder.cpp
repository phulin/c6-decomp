#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217b40
SettlementPreference* SettlementPreferenceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<SettlementPreference>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPreferenceType(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    return row.release();
}

// Linux XP2 RVA 0x2217be0
const char* SettlementPreferenceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SettlementPreferences";
}

// Linux XP2 RVA 0x2217bf0
const char* SettlementPreferenceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PreferenceType FROM SettlementPreferences ORDER BY rowid";
}

} // namespace GameCore::Definition
