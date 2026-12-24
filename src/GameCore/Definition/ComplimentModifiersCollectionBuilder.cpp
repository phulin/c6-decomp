#include "GameCore/Definition/ComplimentModifiersCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ComplimentModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0ad0
GameCore::Definition::ComplimentModifiers * ComplimentModifiersCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222af10
    auto* row = new ComplimentModifiers();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommemorationType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f0b70
const char * ComplimentModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ComplimentModifiers";
}

// Linux XP2 RVA 0x21f0b80
const char * ComplimentModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM ComplimentModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
