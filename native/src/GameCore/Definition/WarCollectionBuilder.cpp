#include "GameCore/Definition/WarCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/War.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f6b0
GameCore::Definition::War * WarCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<War>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetName(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetWarType(query->GetText(3));
    return row.release();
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
