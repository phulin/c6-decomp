#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/AllianceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Alliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8e90
GameCore::Definition::Alliance * AllianceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221860
    auto* row = new Alliance();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllianceType(nullptr);
    } else {
        row->SetAllianceType(query->GetText(1));
    }
    row->SetDescription(query->GetText(2));
    row->SetName(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21e8f80
const char * AllianceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Alliances";
}

// Linux XP2 RVA 0x21e8f90
const char * AllianceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, Description, Name FROM Alliances ORDER BY rowid";
}

} // namespace GameCore::Definition
