#include "GameCore/Definition/Government_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Government_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb320
GameCore::Definition::Government_XP2 * Government_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22367f0
    auto* row = new Government_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFavor(query->GetInt(1));
    row->SetGovernmentType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fb3c0
const char * Government_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governments_XP2";
}

// Linux XP2 RVA 0x21fb3d0
const char * Government_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Favor, GovernmentType FROM Governments_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
