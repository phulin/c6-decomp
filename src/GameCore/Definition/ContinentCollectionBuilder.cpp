#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ContinentCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Continent.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0f90
GameCore::Definition::Continent * ContinentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b430
    auto* row = new Continent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetContinentType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(2));
    }
    return row;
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
