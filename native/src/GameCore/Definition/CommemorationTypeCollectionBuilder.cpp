#include "GameCore/Definition/CommemorationTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CommemorationType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0810
GameCore::Definition::CommemorationType * CommemorationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<CommemorationType>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCategoryDescription(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetCommemorationType(query->GetText(2));
    row->SetDarkAgeBonusDescription(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetGoldenAgeBonusDescription(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetMaximumGameEra(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetMinimumGameEra(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetNormalAgeBonusDescription(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    return row.release();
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
