#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/WarCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/War.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f6b0
GameCore::Definition::War * WarCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22779e0
    auto* row = new War();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(2));
    }
    row->SetWarType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221f7b0
const char * WarCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Wars";
}

// Linux XP2 RVA 0x221f7c0
const char * WarCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Name, WarType FROM Wars ORDER BY rowid";
}

} // namespace GameCore::Definition
