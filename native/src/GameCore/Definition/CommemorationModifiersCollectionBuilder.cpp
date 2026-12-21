#include "GameCore/Definition/CommemorationModifiersCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CommemorationModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f04d0
GameCore::Definition::CommemorationModifiers * CommemorationModifiersCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a920
    auto* row = new CommemorationModifiers();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommemorationType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f0570
const char * CommemorationModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CommemorationModifiers";
}

// Linux XP2 RVA 0x21f0580
const char * CommemorationModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM CommemorationModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
