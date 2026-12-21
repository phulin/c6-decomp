#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217b40
GameCore::Definition::SettlementPreference * SettlementPreferenceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e4c0
    auto* row = new SettlementPreference();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPreferenceType(nullptr);
    } else {
        row->SetPreferenceType(query->GetText(1));
    }
    return row;
}

// Linux XP2 RVA 0x2217be0
const char * SettlementPreferenceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SettlementPreferences";
}

// Linux XP2 RVA 0x2217bf0
const char * SettlementPreferenceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PreferenceType FROM SettlementPreferences ORDER BY rowid";
}

} // namespace GameCore::Definition
