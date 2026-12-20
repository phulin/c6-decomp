#include "GameCore/Definition/ContinentCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Continent.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0f90
GameCore::Definition::Continent * ContinentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Continent>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetContinentType(query->GetText(1));
    row->SetDescription(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x21f1050
const char * ContinentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Continents";
}

// Linux XP2 RVA 0x21f1060
const char * ContinentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ContinentType, Description FROM Continents ORDER BY rowid";
}

} // namespace GameCore::Definition
