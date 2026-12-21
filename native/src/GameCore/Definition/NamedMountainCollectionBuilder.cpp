#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/NamedMountain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203c40
GameCore::Definition::NamedMountain * NamedMountainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240010
    auto* row = new NamedMountain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedMountainType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203cf0
const char * NamedMountainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountains";
}

// Linux XP2 RVA 0x2203d00
const char * NamedMountainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedMountainType FROM NamedMountains ORDER BY rowid";
}

} // namespace GameCore::Definition
