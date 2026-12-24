#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedSeaCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedSea.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204330
GameCore::Definition::NamedSea * NamedSeaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240970
    auto* row = new NamedSea();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedSeaType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22043e0
const char * NamedSeaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedSeas";
}

// Linux XP2 RVA 0x22043f0
const char * NamedSeaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedSeaType FROM NamedSeas ORDER BY rowid";
}

} // namespace GameCore::Definition
