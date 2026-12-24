#include "GameCore/Definition/TypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Type.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ae60
GameCore::Definition::Type * TypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22732b0
    auto* row = new Type();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHash(query->GetInt(1));
    row->SetKind(query->GetText(2));
    row->SetType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221af20
const char * TypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Types";
}

// Linux XP2 RVA 0x221af30
const char * TypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind, Type FROM Types ORDER BY rowid";
}

} // namespace GameCore::Definition
