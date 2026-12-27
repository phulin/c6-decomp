#include "GameCore/Definition/KindCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Kind.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201290
GameCore::Definition::Kind * KindCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d900
    auto* row = new Kind();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHash(query->GetInt(1));
    row->SetKind(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2201330
const char * KindCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Kinds";
}

// Linux XP2 RVA 0x2201340
const char * KindCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind FROM Kinds ORDER BY rowid";
}

} // namespace GameCore::Definition
