#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedDesert.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22037a0
GameCore::Definition::NamedDesert * NamedDesertCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f9d0
    auto* row = new NamedDesert();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedDesertType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203850
const char * NamedDesertCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDeserts";
}

// Linux XP2 RVA 0x2203860
const char * NamedDesertCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedDesertType FROM NamedDeserts ORDER BY rowid";
}

} // namespace GameCore::Definition
