#include "Database/Interfaces.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include <memory>
#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef850
Civic_XP2* Civic_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Civic_XP2>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetIsHiddenUntilPrereqComplete(query->GetBool(2));
    row->SetIsRandomPrereqs(query->GetBool(3));
    return row.release();
}

// Linux XP2 RVA 0x21ef910
const char* Civic_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics_XP2";
}

// Linux XP2 RVA 0x21ef920
const char* Civic_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, HiddenUntilPrereqComplete, RandomPrereqs FROM Civics_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
