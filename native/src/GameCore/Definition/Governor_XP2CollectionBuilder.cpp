#include "GameCore/Definition/Governor_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc140
GameCore::Definition::Governor_XP2 * Governor_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237640
    auto* row = new Governor_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAssignToMajor(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fc1e0
const char * Governor_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governors_XP2";
}

// Linux XP2 RVA 0x21fc1f0
const char * Governor_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AssignToMajor, GovernorType FROM Governors_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
