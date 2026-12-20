#include "GameCore/Definition/CivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efa90
GameCore::Definition::Civilization * CivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Civilization>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdjective(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    row->SetDescription(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetEthnicity(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetName(query->GetText(5));
    row->SetRandomCityNameDepth(query->GetInt(6));
    row->SetStartingCivilizationLevelType(query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x21efbf0
const char * CivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civilizations";
}

// Linux XP2 RVA 0x21efc00
const char * CivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Adjective, CivilizationType, Description, Ethnicity, Name, RandomCityNameDepth, "
           "StartingCivilizationLevelType FROM Civilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
