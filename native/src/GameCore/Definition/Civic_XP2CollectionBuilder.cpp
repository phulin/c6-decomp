#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef850
GameCore::Definition::Civic_XP2 * Civic_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22298e0
    auto* row = new Civic_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetIsHiddenUntilPrereqComplete(query->GetBool(2));
    row->SetIsRandomPrereqs(query->GetBool(3));
    return row;
}

// Linux XP2 RVA 0x21ef910
const char * Civic_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics_XP2";
}

// Linux XP2 RVA 0x21ef920
const char * Civic_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, HiddenUntilPrereqComplete, RandomPrereqs FROM Civics_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
