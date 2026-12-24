#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/CivilizationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efa90
GameCore::Definition::Civilization * CivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229950
    auto* row = new Civilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdjective(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEthnicity(nullptr);
    } else {
        row->SetEthnicity(query->GetText(4));
    }
    row->SetName(query->GetText(5));
    row->SetRandomCityNameDepth(query->GetInt(6));
    row->SetStartingCivilizationLevelType(query->GetText(7));
    return row;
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
