#include "GameCore/Definition/ExcludedGreatPersonClassCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8550
GameCore::Definition::ExcludedGreatPersonClass * ExcludedGreatPersonClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233290
    auto* row = new ExcludedGreatPersonClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatPersonClassType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f85f0
const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedGreatPersonClasses";
}

// Linux XP2 RVA 0x21f8600
const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, TraitType FROM ExcludedGreatPersonClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
