#include "GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219920
GameCore::Definition::TechnologyPrereq * TechnologyPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271aa0
    auto* row = new TechnologyPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPrereqTech(query->GetText(1));
    row->SetTechnology(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22199c0
const char * TechnologyPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TechnologyPrereqs";
}

// Linux XP2 RVA 0x22199d0
const char * TechnologyPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqTech, Technology FROM TechnologyPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
