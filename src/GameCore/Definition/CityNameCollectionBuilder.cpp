#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CityNameCollectionBuilder.hpp"
#include "GameCore/Definition/CityName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef120
const char * CityNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CityNames";
}

// Linux XP2 RVA 0x21ef130
const char * CityNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityName, CivilizationType, ContinentType, ID, LeaderType, SortIndex FROM CityNames "
           "ORDER BY rowid";
}

// Linux XP2 RVA 0x21eef60
CityName * CityNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2228470
    auto* row = new CityName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCityName(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivilizationType(nullptr);
    } else {
        row->SetCivilizationType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetContinentType(nullptr);
    } else {
        row->SetContinentType(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetID(Optional<int>(nullptr));
    } else {
        row->SetID(Optional<int>(query->GetInt(4)));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLeaderType(nullptr);
    } else {
        row->SetLeaderType(query->GetText(5));
    }
    row->SetSortIndex(query->GetInt(6));
    return row;
}

} // namespace GameCore::Definition
