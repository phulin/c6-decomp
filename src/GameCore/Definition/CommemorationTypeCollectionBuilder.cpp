#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/CommemorationTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CommemorationType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0810
GameCore::Definition::CommemorationType * CommemorationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a990
    auto* row = new CommemorationType();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCategoryDescription(nullptr);
    } else {
        row->SetCategoryDescription(query->GetText(1));
    }
    row->SetCommemorationType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDarkAgeBonusDescription(nullptr);
    } else {
        row->SetDarkAgeBonusDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoldenAgeBonusDescription(nullptr);
    } else {
        row->SetGoldenAgeBonusDescription(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNormalAgeBonusDescription(nullptr);
    } else {
        row->SetNormalAgeBonusDescription(query->GetText(7));
    }
    return row;
}

// Linux XP2 RVA 0x21f0a30
const char * CommemorationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CommemorationTypes";
}

// Linux XP2 RVA 0x21f0a40
const char * CommemorationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryDescription, CommemorationType, DarkAgeBonusDescription, "
           "GoldenAgeBonusDescription, MaximumGameEra, MinimumGameEra, NormalAgeBonusDescription FROM "
           "CommemorationTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
