#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedLake.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22039f0
GameCore::Definition::NamedLake * NamedLakeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fcf0
    auto* row = new NamedLake();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedLakeType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203aa0
const char * NamedLakeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedLakes";
}

// Linux XP2 RVA 0x2203ab0
const char * NamedLakeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedLakeType FROM NamedLakes ORDER BY rowid";
}

} // namespace GameCore::Definition
