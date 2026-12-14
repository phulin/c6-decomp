#include "GameCore/Definition/GreatWorkCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/great_work.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd6c0
GreatWork* GreatWorkCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<GreatWork>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAudio(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetEraType(query->ColumnType(2) == Database::Null ? nullptr : query->GetText(2));
    row->SetGreatPersonIndividualType(query->ColumnType(3) == Database::Null ? nullptr : query->GetText(3));
    row->SetGreatWorkObjectType(query->GetText(4));
    row->SetGreatWorkType(query->GetText(5));
    row->SetImage(query->ColumnType(6) == Database::Null ? nullptr : query->GetText(6));
    row->SetName(query->GetText(7));
    row->SetQuote(query->ColumnType(8) == Database::Null ? nullptr : query->GetText(8));
    row->SetTourism(query->GetInt(9));
    return row.release();
}

// Linux XP2 RVA 0x21fd8f0
const char* GreatWorkCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks";
}

// Linux XP2 RVA 0x21fd900
const char* GreatWorkCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Audio, EraType, GreatPersonIndividualType, GreatWorkObjectType, GreatWorkType, Image, "
           "Name, Quote, Tourism FROM GreatWorks ORDER BY rowid";
}

} // namespace GameCore::Definition
