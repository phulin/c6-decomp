#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedOceanCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedOcean.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203e90
GameCore::Definition::NamedOcean * NamedOceanCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240330
    auto* row = new NamedOcean();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedOceanType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203f40
const char * NamedOceanCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedOceans";
}

// Linux XP2 RVA 0x2203f50
const char * NamedOceanCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedOceanType FROM NamedOceans ORDER BY rowid";
}

} // namespace GameCore::Definition
