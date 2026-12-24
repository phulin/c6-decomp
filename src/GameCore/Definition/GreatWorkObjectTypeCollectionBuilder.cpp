#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdb00
GameCore::Definition::GreatWorkObjectType * GreatWorkObjectTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238f90
    auto* row = new GreatWorkObjectType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkObjectType(query->GetText(1));
    row->SetIconString(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetPseudoYieldType(query->GetText(4));
    row->SetValue(query->GetInt(5));
    return row;
}

// Linux XP2 RVA 0x21fdc00
const char * GreatWorkObjectTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorkObjectTypes";
}

// Linux XP2 RVA 0x21fdc10
const char * GreatWorkObjectTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkObjectType, IconString, Name, PseudoYieldType, Value FROM "
           "GreatWorkObjectTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
