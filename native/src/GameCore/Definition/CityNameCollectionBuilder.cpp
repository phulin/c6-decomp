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
    auto row = std::make_unique<CityName>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCityName(query->GetText(1));
    row->SetCivilizationType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetContinentType(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetID(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(4)));
    row->SetLeaderType(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetSortIndex(query->GetInt(6));
    return row.release();
}

} // namespace GameCore::Definition
