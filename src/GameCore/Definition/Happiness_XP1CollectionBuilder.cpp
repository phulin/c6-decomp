#include "GameCore/Definition/Happiness_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe6c0
GameCore::Definition::Happiness_XP1 * Happiness_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22398c0
    auto* row = new Happiness_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHappinessType(query->GetText(1));
    row->SetIdentityPerTurnChange(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x21fe760
const char * Happiness_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Happinesses_XP1";
}

// Linux XP2 RVA 0x21fe770
const char * Happiness_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HappinessType, IdentityPerTurnChange FROM Happinesses_XP1 ORDER BY rowid";
}

} // namespace GameCore::Definition
