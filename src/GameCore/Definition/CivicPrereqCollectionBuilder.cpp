#include "GameCore/Definition/CivicPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef640
GameCore::Definition::CivicPrereq * CivicPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229510
    auto* row = new CivicPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetPrereqCivic(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21ef6e0
const char * CivicPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicPrereqs";
}

// Linux XP2 RVA 0x21ef6f0
const char * CivicPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, PrereqCivic FROM CivicPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
